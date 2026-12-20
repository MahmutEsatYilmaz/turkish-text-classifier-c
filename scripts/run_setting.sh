#!/bin/sh
# Bir ön işleme ayarını baştan eğitir, doğrulama verisinde ölçer. Her ayar
# kendi klasöründe (build/deney/<ad>) çalışır, bu yüzden birkaçı aynı anda
# çalışabilir. Üç MLP seed'i de aynı anda eğitilir.
# Kullanım: scripts/run_setting.sh <ad> <vectorize seçenekleri...>
set -e
kok=$(cd "$(dirname "$0")/.." && pwd)
klasor=$kok/build/deney/$1
shift
rm -rf "$klasor"
mkdir -p "$klasor"
ln -s "$kok/data" "$klasor/data"
cd "$klasor"
"$kok/bin/tsinif" vectorize "$@" data/raw/ttc3600 > vectorize.txt
"$kok/bin/tsinif" nb > nb.txt
"$kok/bin/tsinif" nb -t >> nb.txt
mkdir -p results
printf '1\n2\n3\n' | xargs -P 3 -I S sh -c '"$1" mlp -s S > mlp_S.txt' \
	sh "$kok/bin/tsinif"
