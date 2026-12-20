#!/bin/sh
# build/deney içindeki sonuçları results/ablasyon.csv ve
# results/sozluk_boyu.csv dosyalarında toplar, seçme puanını yazdırır.
set -e
cd "$(dirname "$0")/.."

makro() { awk -F, '$1 == "MAKRO" { print $4 }' "$1"; }

# ad, farklı kelime, sözlük, NB (sayı), NB (TF-IDF), MLP ortalama, MLP std
satir() {
	d=build/deney/$1
	boy=$(sed -n '1s/[^0-9]*\([0-9]*\)[^0-9]*\([0-9]*\).*/\1,\2/p' \
		"$d/vectorize.txt")
	mlp=$(for s in 1 2 3; do makro "$d"/results/mlp_*_s${s}_p10.csv; done | awk '
		{ t += $1; k += $1 * $1 }
		END { if (NR != 3) exit 1
			o = t / NR; v = (k - NR * o * o) / (NR - 1)
			printf "%.6f,%.6f", o, sqrt(v > 0 ? v : 0) }')
	echo "$1,$boy,$(makro "$d/results/nb_counts.csv"),$(makro \
		"$d/results/nb_tfidf.csv"),$mlp"
}

baslik="ayar,farkli,sozluk,nb_sayi,nb_tfidf,mlp,mlp_std"
(echo "$baslik"; for a in 1_ham 2_kucuk 3_kucuk_durak 4_kucuk_kok 5_hepsi \
	6_c_tolower 7_ngram_5000 8_ngram_20000; do satir $a; done) \
	> results/ablasyon.csv
(echo "$baslik"; for a in boy_00500 boy_01000 boy_02000 5_hepsi boy_10000 \
	boy_20000; do satir $a; done) > results/sozluk_boyu.csv
awk -F, 'NR > 1 && $1 !~ /^6_/ { nb = $4 > $5 ? $4 : $5
	printf "%s puan %.6f\n", $1, (nb + $6) / 2 }' results/ablasyon.csv \
	| sort -k3,3nr
