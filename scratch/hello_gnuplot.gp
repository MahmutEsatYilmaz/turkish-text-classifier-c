# Çalıştır: gnuplot scratch/hello_gnuplot.gp
set terminal pngcairo size 800,500
set output 'scratch/bin/hello_gnuplot.png'
set title 'Türkçe harf testi: ç ğ ı ö ş ü İ'
plot sin(x) with lines linewidth 2
