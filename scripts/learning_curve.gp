# Öğrenme eğrisi: results/<ad>_log.csv -> results/<ad>_egri.png
# Çalıştır: gnuplot -e "ad='mlp_g256_r0.1_b32_e300_s42_p10'" scripts/learning_curve.gp
dosya = 'results/'.ad.'_log.csv'
set terminal pngcairo size 1100,480 font ',12'
set output 'results/'.ad.'_egri.png'
set datafile separator ','
stats dosya using 1:4 every ::1 nooutput
en_iyi = STATS_pos_min_y
set grid ytics lc rgb '#dddddd'
set border 3
set tics nomirror
set xlabel 'Epoch'
set arrow from en_iyi, graph 0 to en_iyi, graph 1 nohead dt 2 lc rgb '#777777'
set label sprintf('en iyi epoch: %d', en_iyi) at en_iyi, graph 0.5 right \
	offset -1,0 tc rgb '#555555'
set multiplot layout 1,2 title 'Öğrenme eğrisi: '.ad noenhanced
set title 'Kayıp (çapraz entropi)'
set yrange [0:*]
set key at graph 1, graph 0.65
plot dosya using 1:2 every ::1 with lines lw 2.5 lc rgb '#2a6fbb' \
		title 'Eğitim', \
	dosya using 1:4 every ::1 with lines lw 2.5 lc rgb '#d9701e' \
		title 'Doğrulama'
set title 'Doğruluk'
set yrange [*:1]
set key default
set key bottom right
plot dosya using 1:3 every ::1 with lines lw 2.5 lc rgb '#2a6fbb' \
		title 'Eğitim', \
	dosya using 1:5 every ::1 with lines lw 2.5 lc rgb '#d9701e' \
		title 'Doğrulama'
unset multiplot
