# Sinir ağı ayarı ve öğrenme eğrileri (Adım 8)

## Nasıl arandı?
- Ön işleme sabit: küçük harf, durak sözcük çıkarma ve kök bulma açık (`vectorize -lsk`), 5000 kelimelik sözlük, TF-IDF.
- 18 ayar: gizli katman {1, 2}, nöron {64, 128, 256}, öğrenme hızı {0,1; 0,01; 0,001}.
- Her ayar 3 farklı seed ile eğitildi (toplam 54 eğitim), tablodaki sayılar ortalamadır.
- Grup boyu 32, en çok 300 epoch. Doğrulama kaybı 10 epoch boyunca iyileşmezse eğitim durur ve en iyi epoch'un ağırlıklarına dönülür.
- Yalnızca doğrulama verisine bakıldı, test verisi kullanılmadı.
- Seçme kuralı arama başlamadan belirlendi: ortalama doğrulama kaybı en düşük olan ayar.

Tekrarlamak için: `scripts/grid.sh`. Özet: `results/grid.csv`.

## Sonuç
| Gizli katman | Hız | En iyi epoch | Doğrulama kaybı | Doğruluk | Makro F1 |
|---|---|---|---|---|---|
| 256 | 0,1 | 67 | 0,2275 | 0,9264 | 0,9259 |
| 64 | 0,1 | 67 | 0,2278 | 0,9271 | 0,9266 |
| 256-256 | 0,1 | 18 | 0,2280 | 0,9229 | 0,9222 |
| 128 | 0,1 | 67 | 0,2282 | 0,9243 | 0,9237 |
| 256-256 | 0,01 | 145 | 0,2298 | 0,9222 | 0,9215 |
| 128-128 | 0,01 | 149 | 0,2307 | 0,9264 | 0,9256 |
| 64-64 | 0,1 | 18 | 0,2307 | 0,9271 | 0,9264 |
| 128-128 | 0,1 | 19 | 0,2309 | 0,9264 | 0,9256 |
| 64-64 | 0,01 | 154 | 0,2332 | 0,9243 | 0,9236 |
| 256 | 0,01 | 300 | 0,2604 | 0,9264 | 0,9257 |
| 64 | 0,01 | 300 | 0,2604 | 0,9278 | 0,9271 |
| 128 | 0,01 | 300 | 0,2609 | 0,9257 | 0,9250 |
| 64-64 | 0,001 | 300 | 1,2514 | 0,8847 | 0,8814 |
| 128-128 | 0,001 | 300 | 1,3535 | 0,8812 | 0,8784 |
| 256-256 | 0,001 | 300 | 1,3859 | 0,8757 | 0,8731 |
| 64 | 0,001 | 300 | 1,6004 | 0,8333 | 0,8275 |
| 128 | 0,001 | 300 | 1,6214 | 0,8250 | 0,8179 |
| 256 | 0,001 | 300 | 1,6250 | 0,8264 | 0,8213 |

**Seçilen ve dondurulan ayar:** 1 gizli katman, 256 nöron, hız 0,1, sabır 10. Seed 42 ile eğitim 76. epoch'ta durdu ve en iyi epoch olan 66'ya dönüldü: doğrulama kaybı 0,2296, doğruluk 0,9250, makro F1 0,9245. Yeniden üretmek için: `./bin/tsinif vectorize -lsk data/raw/ttc3600`, ardından `./bin/tsinif mlp`. (`models/mlp_best.bin` artık Adım 9'da seçilen ön işlemeyle eğitilen demo modelidir: `scripts/demo_model.sh`.)

## Yorum
- **Ağın boyu pek fark etmiyor.** 0,1 hızındaki altı ayarın kaybı 0,2275 ile 0,2309 arasında, doğrulukları da birbirine 0,5 puandan yakın (480 haberde yaklaşık 2 haber). 64 nöron da aynı işi görüyor; 256'nın seçilmesi üstünlüğünü kanıtlamaz.
- **Öğrenme hızı önemli.** 0,001 hızıyla ağ 300 epoch'ta öğrenmesini bitiremedi (doğruluk 0,82-0,88). Tek katmanlı 0,01 ayarları da sınıra ulaştığında hâlâ iyileşiyordu. Bu satırlar "bu ayar kötü" değil, "300 epoch yetmedi" demektir.

## Aşırı öğrenme var mı?
Evet, sınırlı ölçüde. Seçilen ağda eğitim doğruluğu 59. epoch'ta %100'e ulaşıyor, doğrulama doğruluğu ise 20. epoch'tan sonra %92-93'te kalıyor. En iyi epoch'ta eğitim kaybı 0,025, doğrulama kaybı 0,230. Yani ağ eğitim haberlerini ezberliyor. Buna karşılık doğrulama kaybı belirgin biçimde yükselmiyor, düzleşiyor; ezberleme doğrulama sonucunu bozmuyor. Erken durdurma eğitimi bu düzlükte bitiriyor.

Grafikler: `results/mlp_g256_r0.1_b32_e300_s42_p10_egri.png` (seçilen ayar) ve `results/mlp_g256_r0.001_b32_e300_s1_p10_egri.png` (hızı çok düşük olan ayar).

## Sınırlar
- Aynı doğrulama verisi hem durma anını hem ayarı seçti. Bu yüzden doğrulama sonuçları biraz iyimserdir, asıl sonuç test verisinden gelecek.
- Ayarlar yalnızca yukarıdaki ön işlemeyle arandı. Adım 9'da başka ön işlemeler de bu ayarla denenecek, onlara özel arama yapılmayacak.
