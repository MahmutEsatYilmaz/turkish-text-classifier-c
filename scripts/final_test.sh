#!/bin/sh
# Dondurulmuş ayarla iki modeli test verisinde ölçer. Ana sonuç seed 42
# bölünmesidir, 43 ve 44 ölçümün tekrarıdır. Plan: report/deney_plani.md
# Süreler karışmasın diye her şey sırayla çalışır; bu sırada bilgisayarda
# başka ağır iş olmamalı.
set -e
cd "$(dirname "$0")/.."
kok=$(pwd)
AYAR="-lk"
NB_GIRDI=nb-tfidf
[ "$NB_GIRDI" = nb-tfidf ] && nb_secenek=-t nb_ad=nb_tfidf \
	|| { nb_secenek=; nb_ad=nb_counts; }

# "Ad süresi: 1.23 sn" satırındaki sayı
sure() { sed -n "s/^$1 süresi: \([0-9.]*\) sn/\1/p" "$2"; }
# CSV'de adı verilen satırın dördüncü sütunu (makro F1 ya da doğruluk)
deger() { awk -F, -v a="$1" '$1 == a { print $4 }' "$2"; }

echo "seed,model,dogruluk,makro_f1" > results/test_ozet.csv
echo "seed,model,egitim_sn,tahmin_ms_belge,bellek_mb" > results/sureler.csv
for s in 42 43 44; do
	d=$kok/build/final/s$s
	rm -rf "$d"
	mkdir -p "$d"
	ln -s "$kok/data" "$d/data"
	cd "$d"
	"$kok/bin/tsinif" vectorize $AYAR -b $s data/raw/ttc3600 > vectorize.txt
	/usr/bin/time -f %M -o nb_bellek.txt \
		"$kok/bin/tsinif" nb $nb_secenek > nb.txt
	/usr/bin/time -f %M -o mlp_bellek.txt \
		"$kok/bin/tsinif" mlp -s $s -o models/mlp.bin > mlp.txt
	"$kok/bin/tsinif" test "$NB_GIRDI" models/$nb_ad.bin test_nb_s$s \
		> nb_test.txt
	"$kok/bin/tsinif" test mlp models/mlp.bin test_mlp_s$s > mlp_test.txt
	cd "$kok"
	belge=$(($(wc -l < data/splits/seed${s}_test.txt) - 1))
	for m in nb mlp; do
		cp "$d"/results/test_${m}_s$s* results/
		echo "$s,$m,$(deger DOGRULUK results/test_${m}_s$s.csv),$(deger \
			MAKRO results/test_${m}_s$s.csv)" >> results/test_ozet.csv
		awk -v s=$s -v m=$m -v e="$(sure Eğitim "$d/$m.txt")" \
			-v t="$(sure Tahmin "$d/${m}_test.txt")" -v n="$belge" \
			-v b="$(tail -1 "$d/${m}_bellek.txt")" 'BEGIN {
			printf "%s,%s,%.4f,%.5f,%.1f\n", s, m, e, t * 1000 / n, b / 1024 }' \
			>> results/sureler.csv
	done
	gnuplot -e "ad='test_nb_s$s'" scripts/confusion_matrix.gp
	gnuplot -e "ad='test_mlp_s$s'" scripts/confusion_matrix.gp
done

# Üç bölünmenin ortalaması ve standart sapması
awk -F, 'NR > 1 { n[$2]++; d[$2] += $3; dd[$2] += $3 * $3
		f[$2] += $4; ff[$2] += $4 * $4 }
	function std(t, k, n) { v = (k - t * t / n) / (n - 1)
		return sqrt(v > 0 ? v : 0) }
	END { print "model,dogruluk,dogruluk_std,makro_f1,makro_f1_std"
		for (m in n) printf "%s,%.4f,%.4f,%.4f,%.4f\n", m, d[m] / n[m],
			std(d[m], dd[m], n[m]), f[m] / n[m], std(f[m], ff[m], n[m]) }' \
	results/test_ozet.csv > results/test_ortalama.csv

# McNemar kesin testi: yalnızca bir modelin bildiği haberler yazı tura gibi
# dağılıyorsa (b ile c birbirine yakınsa) modeller arasında fark yoktur.
paste -d, results/test_nb_s42_predictions.csv \
	results/test_mlp_s42_predictions.csv | awk -F, '
	NR > 1 { if ($1 != $4 || $2 != $5) { print "sıra uyuşmuyor"; exit 1 }
		nb = $2 == $3; mlp = $5 == $6
		ikisi += nb && mlp; b += nb && !mlp; c += !nb && mlp
		hic += !nb && !mlp }
	END { n = b + c; k = b < c ? b : c; terim = 0.5 ^ n; toplam = 0
		for (i = 0; i <= k; i++) { toplam += terim
			terim *= (n - i) / (i + 1) }
		p = 2 * toplam; if (p > 1) p = 1
		print "ikisi_dogru,yalniz_nb,yalniz_mlp,ikisi_yanlis,p"
		printf "%d,%d,%d,%d,%.4f\n", ikisi, b, c, hic, p }' \
	> results/mcnemar.csv
for f in test_ozet test_ortalama mcnemar sureler; do
	echo; column -s, -t results/$f.csv
done
