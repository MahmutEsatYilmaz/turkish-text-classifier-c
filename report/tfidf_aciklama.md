# TF-IDF nasıl hesaplanır?

Model metin okuyamaz, yalnızca sayılarla çalışır. TF-IDF her haberi bir sayı listesine
(vektöre) çevirir: sözlükteki her kelimeye o haber için bir **önem puanı** verir.

Bir kelimenin puanı iki durumda yüksektir:

- **TF (term frequency):** Haberde çok geçiyorsa. "Maç" 5 kez geçiyorsa haber büyük ihtimalle sporla ilgilidir.
- **IDF (inverse document frequency):** Diğer haberlerde az geçiyorsa. "Bir" her haberde
  geçer, konuyu ayırt etmez. "Ofsayt" az haberde geçer, çok şey söyler.

## Formül

```
tf(t, d)    = t kelimesinin d haberinde geçme sayısı
idf(t)      = ln( (1 + N) / (1 + df(t)) ) + 1
tfidf(t, d) = tf(t, d) × idf(t)
sonra haberin bütün puanları, vektörün uzunluğuna (L2 normu) bölünür
```

- `N`: eğitimdeki haber sayısı
- `df(t)`: `t` kelimesinin geçtiği eğitim haberi sayısı (kaç kez geçtiği değil)
- `ln`: doğal logaritma
- Kesirdeki `1 +` sıfıra bölmeyi önler. Sondaki `+ 1`, her haberde geçen kelimenin puanını
  tamamen sıfırlamaz.

## Elle hesaplanan örnek

Üç eğitim haberimiz olsun:

| Haber | Metin |
|---|---|
| D1 | maç gol maç |
| D2 | maç takım |
| D3 | borsa takım |

### 1. Kelimeleri say

| Kelime | D1 (tf) | D2 (tf) | D3 (tf) | df |
|---|---|---|---|---|
| maç | 2 | 1 | 0 | 2 |
| takım | 0 | 1 | 1 | 2 |
| borsa | 0 | 0 | 1 | 1 |
| gol | 1 | 0 | 0 | 1 |

"maç" toplam 3 kez geçer ama 2 haberde bulunur, bu yüzden df = 2.

### 2. IDF'yi hesapla (N = 3)

```
df = 2 (maç, takım):  ln(4 / 3) + 1 = 0,2877 + 1 = 1,2877
df = 1 (borsa, gol):  ln(4 / 2) + 1 = 0,6931 + 1 = 1,6931
```

Daha az haberde geçen "gol" ve "borsa" daha değerli çıktı.

### 3. tf × idf

```
D1:  maç = 2 × 1,2877 = 2,5754     gol   = 1 × 1,6931 = 1,6931
D2:  maç = 1 × 1,2877 = 1,2877     takım = 1 × 1,2877 = 1,2877
D3:  borsa = 1 × 1,6931 = 1,6931   takım = 1 × 1,2877 = 1,2877
```

### 4. L2 normuna böl

Uzun haberde kelimeler daha çok geçer, puanlar büyür. Her vektörü kendi uzunluğuna bölünce
uzun ve kısa haberler karşılaştırılabilir olur.

```
D1 normu = √(2,5754² + 1,6931²) = √9,4992 = 3,0821
D2 normu = √(1,2877² + 1,2877²) = √3,3163 = 1,8211
D3 normu = √(1,6931² + 1,2877²) = √4,5249 = 2,1272
```

**Sonuç:**

| | maç | takım | borsa | gol |
|---|---|---|---|---|
| D1 | 0,8356 | 0 | 0 | 0,5494 |
| D2 | 0,7071 | 0,7071 | 0 | 0 |
| D3 | 0 | 0,6053 | 0,7960 | 0 |

Kontrol: Her satırın karelerinin toplamı 1 olmalı. D1: 0,8356² + 0,5494² ≈ 1.

### 5. Yeni bir haber gelirse

"maç hava maç" eğitimde yoktu. "hava" sözlükte olmadığı için yok sayılır, "maç" için
**eğitimde öğrenilen** IDF kullanılır. Tek kelime kaldığından puanı 1 olur. Yalnızca "hava"
yazan haberde sözlükten hiç kelime yoktur, vektörü tamamen sıfır kalır.

## Neden yalnızca eğitim verisi?

Sözlük, `N` ve `df` yalnızca 2.246 eğitim haberinden hesaplanır. Test haberlerini de saysaydık,
model sınavdan önce soruların hangi kelimeleri içerdiğine dair bilgi almış olurdu. Buna
**veri sızıntısı** denir ve sonuçları olduğundan iyi gösterir.

## Seyrek vektör

Sözlükte 5.000 kelime var, ama bir haberde ortalama 98 tanesi geçiyor. Kalan 4.900 kadar
sıfırı saklamak yerine yalnızca dolu olanları (kelime numarası, değer) çifti olarak tutuyoruz:

```
D1 = [(maç, 0,8356), (gol, 0,5494)]
```

## Kodda nerede?

| Adım | Dosya | Fonksiyon |
|---|---|---|
| df sayma | `src/vocab.c` | `vocab_add_document` |
| En sık kelimeleri seçme, IDF | `src/vocab_select.c` | `vocab_select`, `vocab_compute_idf` |
| tf sayma, tf × idf | `src/tfidf.c` | `tfidf_count_words`, `tfidf_apply` |
| L2 normu | `src/sparse.c` | `sparse_normalize` |
| Yalnızca eğitimden öğrenme | `src/vectorizer.c` | `vectorizer_fit` |

Bu örnekteki sayılar `tests/test_tfidf.c` içinde de var; `make test` kodun aynı sonucu
verdiğini doğrular.
