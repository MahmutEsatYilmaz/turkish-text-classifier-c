# Adım 9 deney planı

Bu plan ablasyon ve test sonuçları görülmeden yazıldı. Sonuçlar: `report/sonuclar.md`.

1. **Ablasyon (doğrulama verisi):** her ayarda sözlük, IDF ve modeller yeniden eğitilir. Naive Bayes hem kelime sayısı hem TF-IDF ile, MLP Adım 8'de dondurulan ayarla ve 3 ağırlık seed'iyle (1, 2, 3) ölçülür, MLP'nin ortalaması alınır.
2. **Karakter n-gram (doğrulama verisi):** yalnızca küçük harf, 3-5 karakterlik parçalar, 5000 ve 20000 özellik.
3. **Seçme kuralı:** iki model de aynı ön işlemeyi kullanır. Puan = (Naive Bayes'in iki girdisinden iyi olanı + MLP ortalaması) / 2, makro F1 ile. En yüksek puan seçilir. Naive Bayes'in girdisi de seçilen satırdaki iyi olandır.
4. **Aday olmayanlar:** C `tolower` satırı (Türkçe için yanlış olduğu baştan biliniyor, etkisini göstermek için var) ve sözlük boyutu eğrisi (yalnızca bilgi verir).
5. **Test verisi:** seçim dondurulduktan sonra ana bölünmede (seed 42) bir kez ölçülür. İki modelin farkı McNemar kesin testiyle değerlendirilir, eşik 0,05.
6. **Tekrar:** aynı dondurulmuş ayarlar 43 ve 44 seed'li bölünmelerle de ölçülür, ortalama ± standart sapma yazılır. Bu bölünmelerin test haberlerinin bir kısmı seed 42'nin eğitim veya doğrulama parçasındadır, yani ayar seçiminde dolaylı olarak kullanılmıştır. Bu yüzden asıl sonuç seed 42'dir.
7. Test sonucu görüldükten sonra hiçbir ayar değiştirilmez.
