#!/bin/sh
# Sinir ağı ayar araması. Her ayarı üç seed ile eğitir, yalnızca doğrulama
# verisine bakar ve özeti results/grid.csv dosyasına yazar (ortalamalar).
# Önce: make && ./bin/tsinif vectorize -lsk data/raw/ttc3600
set -e
cd "$(dirname "$0")/.."

GIZLI="64 128 256 64,64 128,128 256,256"
HIZ="0.1 0.01 0.001"
SEED="1 2 3"
EPOCH=300
SABIR=10

for s in $SEED; do for r in $HIZ; do for g in $GIZLI; do
	echo "$g $r $s"
done; done; done | xargs -P "$(($(nproc) * 3 / 4 + 1))" -L 1 sh -c \
	'./bin/tsinif mlp -g "$1" -r "$2" -s "$3" -e '$EPOCH' -p '$SABIR' \
		> /dev/null' sh

ozet=results/grid.csv
echo "gizli,hiz,en_iyi_epoch,calisan_epoch,dogrulama_kaybi,dogruluk,makro_f1" \
	> $ozet
for r in $HIZ; do for g in $GIZLI; do
	for s in $SEED; do
		ad=results/mlp_g$(echo "$g" | tr , -)_r${r}_b32_e${EPOCH}_s${s}_p$SABIR
		awk -F, 'FNR == 1 { next }
			FILENAME ~ /_log/ { if (kayip == "" || $4 < kayip) {
				kayip = $4; epoch = $1 } son = $1; next }
			$1 == "MAKRO" { f1 = $4 }
			$1 == "DOGRULUK" { dogruluk = $4 }
			END { print epoch, son, kayip, dogruluk, f1 }' \
			"${ad}_log.csv" "$ad.csv"
	done | awk -v g="$(echo "$g" | tr , -)" -v r="$r" '
		{ e += $1; n += $2; k += $3; d += $4; f += $5 }
		END { printf "%s,%s,%.0f,%.0f,%.4f,%.4f,%.4f\n",
			g, r, e / NR, n / NR, k / NR, d / NR, f / NR }'
done; done | sort -t, -k5,5n >> $ozet
column -s, -t $ozet
