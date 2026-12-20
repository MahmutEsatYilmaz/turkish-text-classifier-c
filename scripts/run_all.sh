#!/bin/sh
# Rapordaki bütün tabloları ve grafikleri baştan üretir (results/).
# Veri seti data/raw/ttc3600 içinde olmalı. 16 iş parçacıklı bir bilgisayarda
# yaklaşık 15 dakika sürer. Süre ölçümleri (results/sureler.csv) dışında her
# çalıştırma aynı sonucu verir.
set -e
cd "$(dirname "$0")/.."
make
veri=data/raw/ttc3600
for s in 42 43 44; do
	./bin/tsinif split -s $s $veri > /dev/null
done

echo "== Temel modeller (doğrulama)"
./bin/tsinif vectorize -lsk $veri
for a in 0.01 0.1 0.5 1 2; do
	./bin/tsinif nb -a $a > /dev/null
	./bin/tsinif nb -t -a $a > /dev/null
done
gnuplot -e "ad='nb_counts'" scripts/confusion_matrix.gp
gnuplot -e "ad='nb_tfidf'" scripts/confusion_matrix.gp

echo "== Sinir ağı: ilk sürüm, ezberleme denemesi ve seçilen ayar"
for s in 1 2 3 4 42; do
	./bin/tsinif mlp -g 128 -e 30 -p 0 -s $s > /dev/null
done
./bin/tsinif mlp -g 128 -b 8 -e 60 -p 0 -n 80 > /dev/null
./bin/tsinif mlp > /dev/null

echo "== Ayar araması"
scripts/grid.sh
for ad in mlp_g256_r0.1_b32_e300_s42_p10 mlp_g256_r0.001_b32_e300_s1_p10; do
	gnuplot -e "ad='$ad'" scripts/learning_curve.gp
done
gnuplot -e "ad='mlp_g256_r0.1_b32_e300_s42_p10'" scripts/confusion_matrix.gp

echo "== Ablasyon, n-gram ve sözlük boyu"
scripts/ablation.sh
gnuplot scripts/vocab_size.gp

echo "== Son değerlendirme (test)"
scripts/final_test.sh
scripts/nb_alpha.sh

echo "== Demo modeli (predict komutu)"
scripts/demo_model.sh
