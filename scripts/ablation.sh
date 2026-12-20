#!/bin/sh
# Ön işleme adımlarının etkisi, karakter n-gram ve sözlük boyu deneyleri.
# Yalnızca doğrulama verisine bakar. Plan: report/deney_plani.md
# n-gram ayarları birkaç dakika sürer, o yüzden önce onlar başlar.
set -e
cd "$(dirname "$0")/.."
xargs -P "$(($(nproc) / 5 + 1))" -L 1 scripts/run_setting.sh <<'AYARLAR'
8_ngram_20000 -lc -n 20000
7_ngram_5000 -lc
1_ham -n 5000
2_kucuk -l
3_kucuk_durak -ls
4_kucuk_kok -lk
5_hepsi -lsk
6_c_tolower -ask
boy_00500 -lsk -n 500
boy_01000 -lsk -n 1000
boy_02000 -lsk -n 2000
boy_10000 -lsk -n 10000
boy_20000 -lsk -n 20000
AYARLAR
scripts/ablation_summary.sh
