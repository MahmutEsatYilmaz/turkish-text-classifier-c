# Türkçe metin sınıflandırma (saf C)

Bir haber metninin hangi konuda olduğunu bulan bitirme projesi. Ön işleme, TF-IDF, Naive Bayes ve sinir ağı (geri yayılım dahil) C ile yazıldı; makine öğrenmesi kütüphanesi kullanılmadı.

```
$ ./bin/tsinif predict "Merkez Bankası faiz oranını artırdı, dolar geriledi"
Tahmin: ekonomi
```

Sınıflar: ekonomi, kültür-sanat, sağlık, siyaset, spor, teknoloji.

## Sonuçlar

Eğitimde hiç görülmeyen 486 test haberi (TTC-3600, seed 42):

| Model | Doğruluk | Makro F1 |
|---|---|---|
| Naive Bayes (TF-IDF) | 0,9239 | 0,9242 |
| Sinir ağı (256 nöron) | 0,9342 | 0,9345 |

Aradaki fark istatistiksel olarak anlamlı değil (McNemar, p = 0,38). Bütün tablolar, yorumlar ve hata analizi: [report/sonuclar.md](report/sonuclar.md).

## Kurulum

Ubuntu 24.04'te denendi.

```sh
sudo apt install git build-essential pkg-config libicu-dev uthash-dev
sudo apt install gnuplot-nox time bsdextrautils    # sonuçları yeniden üretmek için
sudo apt install valgrind                          # isteğe bağlı, bellek kontrolü
```

Kök bulucu (Snowball) `third_party/` içinde, ayrıca kurulmaz.

```sh
git clone https://github.com/MahmutEsatYilmaz/turkish-text-classifier-c.git
cd turkish-text-classifier-c
make
make test
```

## Veri seti

TTC-3600 depoda yok, [kaynağından](https://github.com/denopas/TTC-3600) indirilir:

```sh
sudo apt install unar wget
wget https://github.com/denopas/TTC-3600/raw/master/TTC-3600_Orj.rar
mkdir -p data/raw
unar -o data/raw TTC-3600_Orj.rar
mv data/raw/TTC-3600_Orj data/raw/ttc3600
```

Kontrol: `./bin/tsinif stats data/raw/ttc3600` altı sınıf ve toplam 3600 belge göstermeli.

## Demo

Model dosyası depoda yok, bir kez eğitilir (yaklaşık 10 saniye):

```sh
scripts/demo_model.sh
./bin/tsinif predict "Doktorlar grip aşısının önemini vurguladı"
./bin/tsinif predict "$(cat haber.txt)"
```

`models/mlp_best.bin` ağı, sözlüğü, sınıf adlarını ve ön işleme ayarını birlikte tutar; metin eğitimdekiyle aynı adımlardan geçer. Model uzun haberlerle eğitildi, tek cümlede daha kolay yanılır. Altı konunun dışındaki bir metne de bu sınıflardan birini verir.

## Sonuçları yeniden üretmek

```sh
scripts/run_all.sh
```

Bütün deneyleri baştan çalıştırır, `results/` içindeki tabloları ve grafikleri yazar. 16 iş parçacıklı bir bilgisayarda yaklaşık 15 dakika sürer. Rastgelelik seed ile sabittir: aynı tür bilgisayarda süre ölçümleri (`results/sureler.csv`) dışında bütün sayılar aynı çıkar. Grafiklerin yazı tipi bilgisayara göre değişebilir.

## Komutlar

Komutlar proje klasöründen çalıştırılır. Bütün seçenekler için: `./bin/tsinif`

| Komut | Ne yapar |
|---|---|
| `stats <veri>` | Sınıf başına belge ve kelime sayısı |
| `preprocess -lk <dosya>` | Bir metnin ön işlemeden sonraki hali |
| `split <veri>` | Kopyaları çıkarır, veriyi %70/15/15 böler |
| `vectorize -lk <veri>` | Sözlüğü öğrenir, belgeleri vektöre çevirir |
| `nb -t` | Naive Bayes'i eğitir, doğrulama verisinde ölçer |
| `mlp -o <dosya>` | Sinir ağını eğitir, ölçer ve kaydeder |
| `test mlp <dosya> <ad>` | Kayıtlı modeli test verisinde ölçer |
| `predict <metin>` | Metnin sınıfını söyler |

`nb`, `mlp` ve `test` önce `vectorize` ister ve sonuçlarını `results/` içine yazar; oradaki rapor dosyalarının üstüne yazabilirler.

## Klasörler

| Klasör | İçerik |
|---|---|
| `src/`, `include/` | Program; her modül bir `.c` ve `.h` |
| `tests/` | Testler (`make test`, bellek hatası denetimi açık) |
| `scripts/` | Deney ve grafik betikleri |
| `data/splits/` | Sabit eğitim/doğrulama/test bölünmeleri |
| `results/` | Ölçümler ve grafikler |
| `report/` | Deney planı, sonuçlar, TF-IDF açıklaması |
| `scratch/` | İlk kütüphane denemeleri, programın parçası değil |

Yol haritası ve tasarım kararları: [roadmap.md](roadmap.md).

## Kaynaklar

- Veri: Kılınç vd., "TTC-3600: A new benchmark dataset for Turkish text categorization", *Journal of Information Science*, 43(2), 2017. [UCI kaydı](https://archive.ics.uci.edu/dataset/407): CC BY 4.0.
- Kök bulma: [Snowball](https://snowballstem.org). Unicode: [ICU](https://icu.unicode.org). Hash tablosu: [uthash](https://troydhanson.github.io/uthash/).
- Durak sözcükler: Apache Lucene'in Türkçe listesi.
