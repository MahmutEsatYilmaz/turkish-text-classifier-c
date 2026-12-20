# Adım 9 deney planı

Bu plan ablasyon ve test sonuçları görülmeden yazıldı. Sonuçlar: `report/sonuclar.md`.

1. **Ablasyon (doğrulama verisi):** her ayarda sözlük, IDF ve modeller yeniden eğitilir. Naive Bayes hem kelime sayısı hem TF-IDF ile, MLP Adım 8'de dondurulan ayarla ve 3 ağırlık seed'iyle (1, 2, 3) ölçülür, MLP'nin ortalaması alınır.
2. **Karakter n-gram (doğrulama verisi):** yalnızca küçük harf, 3-5 karakterlik parçalar, 5000 ve 20000 özellik.
3. **Seçme kuralı:** iki model de aynı ön işlemeyi kullanır. Puan = (Naive Bayes'in iki girdisinden iyi olanı + MLP ortalaması) / 2, makro F1 ile. En yüksek puan seçilir. Naive Bayes'in girdisi de seçilen satırdaki iyi olandır.
4. **Aday olmayanlar:** C `tolower` satırı (Türkçe için yanlış olduğu baştan biliniyor, etkisini göstermek için var) ve sözlük boyutu eğrisi (yalnızca bilgi verir).
5. **Test verisi:** seçim dondurulduktan sonra ana bölünmede (seed 42) bir kez ölçülür. İki modelin farkı McNemar kesin testiyle değerlendirilir, eşik 0,05.
6. **Tekrar:** aynı dondurulmuş ayarlar 43 ve 44 seed'li bölünmelerle de ölçülür, ortalama ± standart sapma yazılır. Bu bölünmelerin test haberlerinin bir kısmı seed 42'nin eğitim veya doğrulama parçasındadır, yani ayar seçiminde dolaylı olarak kullanılmıştır. Bu yüzden asıl sonuç seed 42'dir.
7. Test sonucu görüldükten sonra hiçbir ayar değiştirilmez.

## Ek deney: Naive Bayes'in yumuşatma katsayısı

Bu bölüm ana test sonuçları görüldükten **sonra**, bu deneyin test sonucu görülmeden yazıldı. Neden: sinir ağı için 18 ayar denendi, Naive Bayes ise α = 1 ile bırakıldı. Bu, karşılaştırmada sinir ağını kayırıyor olabilir.

1. **Adaylar:** α ∈ {0,001; 0,01; 0,1; 0,5; 1; 2}. Ön işleme ve girdi dondurulan ayardaki gibidir (küçük harf + kök bulma, TF-IDF).
2. **Seçme kuralı:** seed 42'nin doğrulama verisinde makro F1'i en yüksek olan α. Eşitlikte büyük olan seçilir.
3. **Test:** yalnızca seçilen α, 42, 43 ve 44 bölünmelerinde birer kez ölçülür. Sinir ağıyla fark yine seed 42'de McNemar kesin testiyle değerlendirilir.
4. **Raporlama:** sonuç ne olursa olsun yazılır. Ana tablo değişmez, çünkü o ayarlar test görülmeden dondurulmuştu. Bu deney ona ektir.
5. Önceden bilinenler: Adım 6'da üç adımlı ön işlemeyle küçük α'lar doğrulamada biraz daha iyiydi. Bu ön işlemeyle 0,01 (0,926), 1 (0,918) ve 2 (0,912) doğrulama sonuçları da görülmüştü.
