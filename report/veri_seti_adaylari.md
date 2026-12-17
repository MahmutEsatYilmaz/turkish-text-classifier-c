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

## Danışmana sorulacaklar

1. TTC-3600 uygun mu?
2. Kopya belgeler çıkarılsın mı? (Çıkarılırsa sınıflar tam dengeli kalmaz.)
