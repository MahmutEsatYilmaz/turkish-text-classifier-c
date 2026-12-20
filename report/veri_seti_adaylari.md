# Veri seti adayları (Adım 0)

17 Aralık 2026'da incelendi. "Ölçüldü" yazan sayılar indirilen dosyalardan hesaplandı.

| | TTC-3600 | Interpress (Lite) | Duygu analizi (winvoker) |
|---|---|---|---|
| Konu | Haber kategorisi | Haber kategorisi | Olumlu / olumsuz / nötr |
| Sınıf | 6 | 10 | 3 |
| Örnek | 3.600 (ölçüldü) | 273.601 (veri kartı) | 440.679 eğitim (ölçüldü), yaklaşık 49 bin test |
| Dağılım | Her sınıfta 600 (ölçüldü) | Ölçülmedi | 235.949 / 50.905 / 153.825 (ölçüldü) |
| Ortalama kelime | 248 (ölçüldü) | Ölçülmedi | 23 / 37 / 9 (ölçüldü) |
| Format | Sınıf başına klasör, UTF-8 `.txt` | Hugging Face betiği, yaklaşık 343 MB | CSV |
| Lisans | CC BY 4.0 (UCI kaydı) | Bilinmiyor | CC BY-SA 4.0 (veri kartı) |

## Öneri: TTC-3600

- Dengeli, küçük, makalesi yayımlanmış; sonuçlar literatürle karşılaştırılabilir.
- Duygu setindeki nötr sınıfın neredeyse tamamı Vikipedi cümlesi: model duyguyu değil
  metnin kaynağını öğrenebilir.
- Interpress'in lisansı belirsiz; veri kartı OCR ve yazım hataları olduğunu söylüyor.

## TTC-3600'de dikkat edilecekler (ölçüldü)

- **Tekrarlar:** Büyük/küçük harf, noktalama ve boşluk farkı yok sayılınca 205 belge
  başka bir belgenin kopyası (97'si kültür-sanat). Kopyalar eğitim ve teste ayrı düşerse
  veri sızıntısı olur. Ayrıca neredeyse aynı olan çiftler de var (54 çiftte benzerlik
  0,9 ve üstü). Bölmeden önce nasıl ele alınacağına karar verilmeli.
- **Sınıf çakışması:** 1 kopya grubu iki farklı sınıfta geçiyor.
- **BOM:** 2.346 dosyanın başında UTF-8 BOM var; okurken atlanmalı.
- **Kısa belgeler:** 20 belge 20 kelimeden kısa.

## Kaynak

- Orijinal metinler: https://github.com/denopas/TTC-3600 (`TTC-3600_Orj.rar`). Depoda ayrı
  bir lisans dosyası yok; lisans bilgisi UCI kaydından.
- UCI kaydı (hazır ARFF sürümü): https://archive.ics.uci.edu/dataset/407, DOI 10.24432/C5P32W
- Makale: Kılınç vd., "TTC-3600: A new benchmark dataset for Turkish text categorization",
  *Journal of Information Science*, 43(2), 174-185, 2017.
- https://huggingface.co/datasets/yavuzkomecoglu/interpress_news_category_tr_lite
- https://huggingface.co/datasets/winvoker/turkish-sentiment-analysis-dataset

## Kararlar (Adım 3)

- Danışmanın onayıyla TTC-3600 seçildi.
- **Kopyalar çıkarıldı:** Beşli kelime dizilerinin en az yarısı ortak olan (Jaccard >= 0,5)
  haberlerden yalnızca ilki kaldı; benzer iki haberin sınıfı farklıysa ikisi de çıkarıldı.
  Böylece 388 belge çıktı, 3.212 belge kaldı. Orijinal dosyalar silinmedi.
- **Bölme:** Katmanlı %70/15/15, seed 42: 2.246 eğitim, 480 doğrulama, 486 test.

## Ön işlemede çözülen sorunlar (Adım 2)

- **HTML kodları:** 2.777 yerde `&uuml;` gibi kodlar kalmış, %89'u spor haberlerinde.
  Çözülmezse `uuml` sahte bir "spor" kelimesi olur.
- **Bozuk kesme işareti:** 5.744 yerde `'` yerine U+0092 var (yanlış çevrilmiş Windows-1254).
- **Durak sözcükler:** Apache Lucene'in Türkçe listesi (Apache 2.0); Can vd., "Information
  Retrieval on Turkish Texts" (JASIST, 2008) listesiyle birleştirilmiş.
- **Kalan sınırlar:** Snowball bazen fazla keser (`Aydın` → `a`, `önce` → `ö`). Türkçe küçük
  harf kuralı yabancı kısaltmaları değiştirir (`IMF` → `ımf`), ama her yerde aynı olduğu için
  kelime yine tek biçimdedir.
