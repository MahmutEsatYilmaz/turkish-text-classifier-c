# Karışıklık matrisini çizer: results/<ad>_matrix.csv -> results/<ad>_matrix.png
# Çalıştır: gnuplot -e "ad='nb'" scripts/confusion_matrix.gp
dosya = 'results/'.ad.'_matrix.csv'
set terminal pngcairo size 900,750 font ',13'
set output 'results/'.ad.'_matrix.png'
set datafile separator ','
set title 'Karışıklık matrisi: '.ad noenhanced
set xlabel 'Tahmin edilen sınıf'
set ylabel 'Gerçek sınıf'
set yrange [] reverse
set xtics rotate by -35
set palette defined (0 'white', 1 '#2a6fbb')
set cbrange [0:*]
unset key
stats dosya matrix rowheaders columnheaders nooutput
esik = STATS_max / 2
renk(x) = x > esik ? 0xffffff : 0x000000
plot dosya matrix rowheaders columnheaders with image, \
     dosya matrix rowheaders columnheaders \
         using 1:2:(sprintf('%d', $3)):(renk($3)) with labels tc rgb variable
