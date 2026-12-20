# Sözlük boyu ile başarı: results/sozluk_boyu.csv -> results/sozluk_boyu.png
# Çalıştır: gnuplot scripts/vocab_size.gp
dosya = 'results/sozluk_boyu.csv'
set terminal pngcairo size 800,500 font ',12'
set output 'results/sozluk_boyu.png'
set datafile separator ','
set title 'Sözlük boyu ve başarı (doğrulama verisi)'
set xlabel 'Sözlükteki kelime sayısı (logaritmik)'
set ylabel 'Makro F1'
set logscale x
set xrange [400:22000]
set yrange [0.87:0.95]
set grid ytics lc rgb '#dddddd'
set border 3
set tics nomirror
set key top left
plot dosya using 3:6:7:xtic(3) every ::1 with yerrorlines lw 2 pt 7 \
		lc rgb '#d9701e' title 'Sinir ağı (3 seed, ± std)', \
	dosya using 3:5 every ::1 with linespoints lw 2 pt 7 \
		lc rgb '#2a6fbb' title 'Naive Bayes, TF-IDF', \
	dosya using 3:4 every ::1 with linespoints lw 2 pt 7 dt 2 \
		lc rgb '#7aa6d6' title 'Naive Bayes, kelime sayısı'
