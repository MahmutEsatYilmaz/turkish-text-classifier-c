#!/bin/sh
# Ek deney: Naive Bayes'in yumuşatma katsayısını doğrulama verisinde seçer,
# seçileni testte ölçer. Plan: report/deney_plani.md
# Önce: scripts/final_test.sh (sinir ağının tahminleri results/ içinde olmalı)
set -e
cd "$(dirname "$0")/.."
kok=$(pwd)
# Eşitlikte büyük olan seçilsin diye büyükten küçüğe
ADAYLAR="2 1 0.5 0.1 0.01 0.001"

# CSV'de adı verilen satırın dördüncü sütunu (makro F1 ya da doğruluk)
deger() { awk -F, -v a="$1" '$1 == a { print $4 }' "$2"; }
# nb komutu α = 1 için dosya adına ek koymaz
ad() { [ "$1" = 1 ] && echo nb_tfidf || echo "nb_tfidf_a$1"; }
hazirla() {
	rm -rf "$kok/build/alpha/s$1"
	mkdir -p "$kok/build/alpha/s$1"
	cd "$kok/build/alpha/s$1"
	ln -s "$kok/data" data
	"$kok/bin/tsinif" vectorize -lk -b "$1" data/raw/ttc3600 > vectorize.txt
}

hazirla 42
echo "alpha,dogruluk,makro_f1" > "$kok/results/nb_alpha_dogrulama.csv"
for a in $ADAYLAR; do
	"$kok/bin/tsinif" nb -t -a "$a" > nb.txt
	f=results/$(ad "$a").csv
	echo "$a,$(deger DOGRULUK "$f"),$(deger MAKRO "$f")" \
		>> "$kok/results/nb_alpha_dogrulama.csv"
done
secilen=$(awk -F, 'NR > 1 && $3 > en { en = $3; a = $1 } END { print a }' \
	"$kok/results/nb_alpha_dogrulama.csv")
echo "Seçilen alpha: $secilen"

echo "seed,alpha,dogruluk,makro_f1" > "$kok/results/nb_alpha_test.csv"
for s in 42 43 44; do
	hazirla $s
	"$kok/bin/tsinif" nb -t -a "$secilen" > nb.txt
	"$kok/bin/tsinif" test nb-tfidf "models/$(ad "$secilen").bin" \
		test_nb_alpha_s$s > test.txt
	cp results/test_nb_alpha_s$s* "$kok/results/"
	f=results/test_nb_alpha_s$s.csv
	echo "$s,$secilen,$(deger DOGRULUK $f),$(deger MAKRO $f)" \
		>> "$kok/results/nb_alpha_test.csv"
done
cd "$kok"
scripts/mcnemar.sh results/test_nb_alpha_s42_predictions.csv \
	results/test_mlp_s42_predictions.csv > results/nb_alpha_mcnemar.csv
for f in nb_alpha_dogrulama nb_alpha_test nb_alpha_mcnemar; do
	echo; column -s, -t results/$f.csv
done
