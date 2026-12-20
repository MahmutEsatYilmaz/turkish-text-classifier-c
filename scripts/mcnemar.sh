#!/bin/sh
# McNemar kesin testi: yalnızca bir modelin bildiği haberler yazı tura gibi
# dağılıyorsa (b ile c birbirine yakınsa) modeller arasında fark yoktur.
# Kullanım: scripts/mcnemar.sh <nb_predictions.csv> <mlp_predictions.csv>
set -e
paste -d, "$1" "$2" | awk -F, '
	NR > 1 { if ($1 != $4 || $2 != $5) { print "sıra uyuşmuyor"; exit 1 }
		nb = $2 == $3; mlp = $5 == $6
		ikisi += nb && mlp; b += nb && !mlp; c += !nb && mlp
		hic += !nb && !mlp }
	END { n = b + c; k = b < c ? b : c; terim = 0.5 ^ n; toplam = 0
		for (i = 0; i <= k; i++) { toplam += terim
			terim *= (n - i) / (i + 1) }
		p = 2 * toplam; if (p > 1) p = 1
		print "ikisi_dogru,yalniz_nb,yalniz_mlp,ikisi_yanlis,p"
		printf "%d,%d,%d,%d,%.4f\n", ikisi, b, c, hic, p }'
