#!/bin/sh
# predict komutunun kullandığı models/mlp_best.bin dosyasını üretir: son ayarla
# (küçük harf + kök bulma, seed 42) eğitilen ağ. build/demo içinde çalışır,
# böylece rapordaki results/ dosyalarının üstüne yazmaz.
# Önce: make. Veri seti data/raw/ttc3600 içinde olmalı. Yaklaşık 10 saniye.
set -e
kok=$(cd "$(dirname "$0")/.." && pwd)
klasor=$kok/build/demo
rm -rf "$klasor"
mkdir -p "$klasor" "$kok/models"
ln -s "$kok/data" "$klasor/data"
cd "$klasor"
"$kok/bin/tsinif" vectorize -lk data/raw/ttc3600 > vectorize.txt
"$kok/bin/tsinif" mlp -o models/mlp_best.bin > mlp.txt
cp models/mlp_best.bin "$kok/models/mlp_best.bin"
echo "Hazır: models/mlp_best.bin"
