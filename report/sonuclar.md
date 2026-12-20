# Karşılaştırma, ablasyon ve hata analizi (Adım 9)

Seçme kuralları sonuçlardan önce yazıldı: `report/deney_plani.md`. Hepsini baştan üretmek için: `scripts/run_all.sh`.

## Tablo 1: Ablasyon (doğrulama verisi, makro F1)
| Ayar | Eğitimdeki farklı kelime | NB, kelime sayısı | NB, TF-IDF | MLP (3 seed) | Puan |
|---|---|---|---|---|---|
| 1. Hiçbiri | 84706 | 0,9087 | 0,9048 | 0,9252 ± 0,0012 | 0,9169 |
| 2. Küçük harf | 71894 | 0,9158 | 0,9179 | 0,9267 ± 0,0032 | 0,9223 |
| 3. Küçük harf + durak sözcük çıkarma | 71694 | 0,9218 | 0,9135 | 0,9168 ± 0,0032 | 0,9193 |
| **4. Küçük harf + kök bulma (seçilen)** | 34096 | 0,9159 | 0,9184 | 0,9283 ± 0,0001 | 0,9234 |
| 5. Üçü birden | 34065 | 0,9177 | 0,9206 | 0,9259 ± 0,0043 | 0,9233 |
| 6. Üçü birden, ICU yerine C `tolower` | 37708 | 0,9111 | 0,9206 | 0,9244 ± 0,0021 | - |
| 7. Karakter n-gram, 5000 | 131680 | 0,8750 | 0,8753 | 0,9119 ± 0,0012 | 0,8936 |
| 8. Karakter n-gram, 20000 | 131680 | 0,9053 | 0,9057 | 0,9347 ± 0,0021 | 0,9202 |

1-7. ayarlarda sözlük 5000 kelimedir. Puan, iki Naive Bayes sonucundan iyi olanı ile MLP'nin ortalamasıdır. 6. ayar baştan aday değildi.

**Seçilen ayar:** küçük harf + kök bulma, durak sözcükler kalıyor, sözlük 5000, Naive Bayes girdisi TF-IDF.

- **Ön işlemenin etkisi küçük.** Kelime tabanlı ayarların puanları 0,917 ile 0,923 arasında. Doğrulama verisinde bir haber yaklaşık 0,002 eder, yani farklar birkaç haberdir. 4. ve 5. ayar arasındaki fark (0,0001) pratikte eşitliktir; seçimi kural yaptı.
- **Kök bulma sözlüğü yarıya indiriyor** (yaklaşık 72 bin farklı kelimeden 34 bine) ve başarıyı düşürmüyor.
- **Durak sözcük çıkarmanın faydası görülmedi.** Kök bulma yokken MLP'yi biraz düşürdü (0,9267'den 0,9168'e).
- **C `tolower`** bu veride belirgin bir kayıp yaratmadı (MLP 0,9244, ICU ile 0,9259). Farklı kelime sayısını ise 34065'ten 37708'e çıkardı: büyük Ç, Ğ, İ, Ö, Ş, Ü küçülmediği için aynı kelime iki ayrı kelime sayılıyor.
- **Karakter n-gram:** 20000 parçayla MLP tablodaki en yüksek değeri aldı (0,9347), ama Naive Bayes düştü. Ortak ayar kuralı bu yüzden onu seçmedi. Belge başına ortalama yaklaşık 1700 parça düştüğü için eğitimi de çok daha yavaş.

## Sözlük boyu (doğrulama verisi, makro F1)
| Sözlük | NB, kelime sayısı | NB, TF-IDF | MLP |
|---|---|---|---|
| 500 | 0,8898 | 0,8857 | 0,8939 |
| 1000 | 0,9024 | 0,9071 | 0,9079 |
| 2000 | 0,9070 | 0,9076 | 0,9235 |
| 5000 | 0,9177 | 0,9206 | 0,9259 |
| 10000 | 0,9222 | 0,9184 | 0,9285 |
| 17068 | 0,9287 | 0,9206 | 0,9313 |

Son satırda 20000 istendi, en az iki belgede geçen kelime sayısı 17068 olduğu için orada kaldı. MLP'nin başarısı sözlükle birlikte artmayı sürdürüyor, 5000'den sonraki artış küçük. Plan gereği bu tablo ayar seçmek için kullanılmadı. Grafik: `results/sozluk_boyu.png`.

## Tablo 3: Son karşılaştırma (test verisi)
| Model | Doğruluk (seed 42) | Makro F1 (seed 42) | Doğruluk (3 bölünme) | Makro F1 (3 bölünme) |
|---|---|---|---|---|
| Naive Bayes (TF-IDF) | 0,9239 | 0,9242 | 0,9259 ± 0,0094 | 0,9258 ± 0,0098 |
| Sinir ağı (256 nöron) | 0,9342 | 0,9345 | 0,9348 ± 0,0031 | 0,9348 ± 0,0033 |

Asıl sonuç seed 42'dir (486 haber). ± değerleri üç bölünmenin standart sapmasıdır.

**Fark anlamlı mı?** Seed 42'de 441 haberi iki model de bildi, 24 haberi ikisi de bilemedi. Yalnızca Naive Bayes'in bildiği 8, yalnızca sinir ağının bildiği 13 haber var. McNemar kesin testinde p = 0,38, eşik 0,05'in çok üstünde. Sinir ağı üç bölünmede de önde, ama bu veriyle daha iyi olduğu istatistiksel olarak gösterilemedi.

**Tekrarların sınırı:** 43 ve 44 bölünmelerindeki 486 test haberinin sırasıyla 410'u ve 419'u, ayarların seçildiği seed 42 bölünmesinde eğitim veya doğrulama parçasındaydı. Modeller her bölünmede yeniden eğitildi, yani kendi test haberlerini görmediler. Ancak bu iki sonuç seed 42 kadar bağımsız değildir, yalnızca ölçümün ne kadar oynadığını gösterir.

## Ek deney: Naive Bayes'in yumuşatma katsayısı (α)
Sinir ağı için 18 ayar denenirken Naive Bayes α = 1 ile bırakılmıştı. Bunun sonucu etkileyip etkilemediğine ana test sonuçlarından sonra bakıldı. Kurallar deneyden önce yazıldı: `report/deney_plani.md`. Tekrarlamak için: `scripts/nb_alpha.sh`.

| α | Doğruluk (doğrulama) | Makro F1 (doğrulama) |
|---|---|---|
| 2 | 0,9125 | 0,9120 |
| 1 | 0,9188 | 0,9184 |
| 0,5 | 0,9188 | 0,9182 |
| 0,1 | 0,9167 | 0,9159 |
| **0,01 (seçilen)** | 0,9271 | 0,9262 |
| 0,001 | 0,9250 | 0,9242 |

| Naive Bayes (test) | Doğruluk (seed 42) | Makro F1 (seed 42) | Makro F1 (3 bölünme) |
|---|---|---|---|
| α = 1 (ana sonuç) | 0,9239 | 0,9242 | 0,9258 ± 0,0098 |
| α = 0,01 | 0,9239 | 0,9235 | 0,9247 ± 0,0084 |

α = 0,01 doğrulamada daha iyiydi, ama testte kazanç sağlamadı: seed 42'de doğru bilinen haber sayısı yine 449. Sinir ağıyla fark yine anlamlı değil (yalnızca Naive Bayes'in bildiği 10, yalnızca sinir ağının bildiği 15 haber, p = 0,42). Yani ana karşılaştırmanın sonucu α'nın ayarlanmamış olmasından kaynaklanmıyor.

## Süre ve bellek (üç bölünmenin ortalaması)
| Model | Eğitim | Haber başına tahmin | En yüksek bellek |
|---|---|---|---|
| Naive Bayes (TF-IDF) | 0,0003 sn | 0,6 µs | 7,7 MB |
| Sinir ağı (256 nöron) | 8,4 sn | 7,5 µs | 36,6 MB |

Intel Core i5-13500H, tek iş parçacığı. Süreler yalnızca modelin kendisini ölçer; metnin okunması, ön işlemesi ve vektöre çevrilmesi dahil değildir. Sinir ağının eğitim süresine her epoch sonundaki ölçümler dahildir. Bellek, vektörler yüklüyken eğitim programının tamamıdır. Süreler her çalıştırmada biraz değişir (`results/sureler.csv`).

Naive Bayes neredeyse aynı başarıyı binlerce kat kısa eğitimle veriyor.

## Hata analizi (sinir ağı, test verisi, seed 42)
Sinir ağı 486 haberin 32'sinde yanıldı. 24'ünde Naive Bayes de yanıldı, yani hataların çoğu modele değil habere bağlı görünüyor. En çok karışan üç çiftin hepsinde teknoloji var: ekonomi-teknoloji 8, sağlık-teknoloji 5, kültür sanat-teknoloji 4. Bu 17 haber okunup kategorilere ayrıldı. Uzun haberlerin baş kısmı okundu, kategoriler özneldir.

| Kategori | Sayı |
|---|---|
| Konusu iki sınıfa da uyuyor | 9 |
| Genel bilim haberi (veri setinde bilim sınıfı yok) | 5 |
| Başka konuyu çağrıştıran kelimeler | 2 |
| Nedeni metinden anlaşılmıyor | 1 |

| Sıra | Dosya | Gerçek | Tahmin | Konu | Kategori |
|---|---|---|---|---|---|
| 5 | ekonomi/c (597) | ekonomi | teknoloji | Teknoloji Bakanı'nın milli lokomotif açıklaması | iki sınıf |
| 8 | ekonomi/c (154) | ekonomi | teknoloji | Toplu ulaşımda elektronik kart sorunu | iki sınıf |
| 65 | ekonomi/c (167) | ekonomi | teknoloji | Bankanın reklam cezasına savunması | anlaşılmıyor |
| 427 | teknoloji/c (86) | teknoloji | ekonomi | Google'da en çok aranan kelimeler (dolar, uçak bileti...) | çağrışım |
| 430 | teknoloji/c (391) | teknoloji | ekonomi | Panasonic'in yatırım ve büyüme planı | iki sınıf |
| 431 | teknoloji/c (489) | teknoloji | ekonomi | Okullara internet altyapısı sözleşmesi | iki sınıf |
| 471 | teknoloji/c (206) | teknoloji | ekonomi | Bilişim Vadisi'nin temel atma töreni | iki sınıf |
| 483 | teknoloji/c (366) | teknoloji | ekonomi | Bilgi Teknolojileri Kurumu'na üye ataması | iki sınıf |
| 180 | saglik/c (65) | sağlık | teknoloji | Mevsim ve doğurganlık araştırması | bilim |
| 207 | saglik/c (379) | sağlık | teknoloji | Elektronik reçete | iki sınıf |
| 214 | saglik/c (394) | sağlık | teknoloji | İklim değişikliği ve muz | bilim |
| 407 | teknoloji/c (52) | teknoloji | sağlık | Vücudu soğutarak canlandırma yöntemi | iki sınıf |
| 415 | teknoloji/c (464) | teknoloji | sağlık | Devenin gen haritası | bilim |
| 136 | kultursanat/c (341) | kültür sanat | teknoloji | Bridget Jones romanı (internet, Facebook, Twitter) | çağrışım |
| 151 | kultursanat/c (138) | kültür sanat | teknoloji | Dijital oyun sektörü söyleşisi | iki sınıf |
| 404 | teknoloji/c (370) | teknoloji | kültür sanat | Nobel Kimya Ödülü | bilim |
| 422 | teknoloji/c (339) | teknoloji | kültür sanat | Stephen Hawking söyleşisi | bilim |

17 haberin 6'sı 100 kelimeden kısa. Kök bulucunun hatalara etkisi incelenmedi.

## Gelecek çalışmalar
Bunlar test sonucu görüldükten sonra ortaya çıktığı için bu projedeki modellere uygulanmadı.
- Bir habere birden fazla etiket vermek: hataların yarısı iki konulu haberler.
- MLP için 20000 karakter n-gram'ı veya daha büyük sözlüğü ayrı bir test verisiyle denemek.
- Daha büyük veri seti: 486 test haberiyle 1 puanlık farkı kanıtlamak zor.
