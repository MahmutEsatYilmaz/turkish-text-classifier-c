# Yol Haritası: C ile Türkçe Metin Sınıflandırma

> Bu dosya, öneri raporundaki projeyi baştan sona geliştirmen için bir rehber.
> Takvim yok. Sırayla ilerle, her adımın **"Bitti sayılır"** maddeleri sağlanmadan sonrakine geçme.
> Varsayım: C'yi orta-ileri seviyede biliyorsun (pointer, struct, dinamik bellek, dosya G/Ç), ama makine öğrenmesi ve doğal dil işleme (NLP) tarafında yenisin.

---

## İçindekiler

0. [Büyük resim](#0-büyük-resim)
1. [Öğrenmen gereken konular](#1-öğrenmen-gereken-konular)
2. [Kullanacağın kütüphaneler ve kurulum](#2-kullanacağın-kütüphaneler-ve-kurulum)
3. [Proje yapısı](#3-proje-yapısı)
4. [Adım adım geliştirme](#4-adım-adım-geliştirme)
5. [Deney planı](#5-deney-planı)
6. [Bitirme raporu iskeleti](#6-bitirme-raporu-iskeleti)
7. [Kaynaklar](#7-kaynaklar)
8. [Sık yapılan hatalar](#8-sık-yapılan-hatalar)

---

## 0. Büyük resim

Projenin tamamı tek bir boru hattıdır (pipeline). Her kutu ayrı bir C modülü olacak:

```
 Ham veri (CSV/TXT, UTF-8)
        │
        ▼
 [1] Okuma ──► (metin, etiket) çiftleri
        │
        ▼
 [3] Veri bölme: eğitim / doğrulama / test   (ham belge indeksleri üzerinde, sabit seed,
        │                                     bir kez yapılır, dosyaya kaydedilir)
        ▼
 [2] Ön işleme: Türkçe küçük harf → noktalama/sayı temizliği → kelimelere bölme
               → (ops.) durak sözcük çıkarma → (ops.) kök bulma
        │      (her ablasyon ayarında yeniden yapılır; bölünme değişmez)
        ▼
 [4] Sözlük + IDF  ◄── YALNIZCA eğitim verisinden
        │
        ▼
 [5] TF-IDF vektörleri (her metin → sayı listesi)
        │
        ├──────────────► [6a] Naive Bayes (temel model)
        └──────────────► [6b] MLP sinir ağı (FANN veya kendi kodun)
                                │
                                ▼
 [7] Ölçütler: doğruluk, kesinlik, duyarlılık, F1, karışıklık matrisi
        │
        ▼
 [8] Deneyler: karşılaştırma, ablasyon, hata analizi, (ops.) karakter n-gram
        │
        ▼
 [9] Grafikler (gnuplot) + tablolar → rapor ve sunum
```

Akılda tutman gereken üç kural (raporda da yazıyor):

1. **Aynı veri bölünmesi ve aynı seed** tüm modellerde kullanılır.
2. **Sözlük ve IDF yalnızca eğitim verisinden** hesaplanır (veri sızıntısı olmasın).
3. **Ayarlar doğrulama verisiyle seçilir, test verisine en sonda bir kez bakılır.**

---

## 1. Öğrenmen gereken konular

Her konu için "neden lazım" ve "ne kadar derin" belirttim. Hepsini en başta bitirmen gerekmiyor; [4. bölümdeki](#4-adım-adım-geliştirme) her adım hangi konuya ihtiyaç duyduğunu söylüyor.

### 1.1 Makine öğrenmesinin temelleri (önce bunlar)

| Konu | Neden lazım | Öğrenince cevaplayabilmen gereken soru |
|---|---|---|
| Denetimli öğrenme, sınıflandırma | Projenin özü bu | "Etiketli veri" nedir, model neyi öğrenir? |
| Eğitim / doğrulama / test ayrımı | Adil karşılaştırma | Neden test verisiyle ayar yapılmaz? |
| Aşırı öğrenme (overfitting), yetersiz öğrenme | MLP ayarı ve öğrenme eğrileri | Eğitim doğruluğu %99, doğrulama %70 ise ne oluyordur? |
| Veri sızıntısı (data leakage) | Raporda özellikle vurgulanıyor | IDF'yi tüm veriden hesaplamak neden sızıntıdır? |
| Katmanlı (stratified) bölme | Sınıf dengesizliği varsa | Her sınıfın oranı neden üç kümede de aynı olmalı? |
| Hiperparametre ve ızgara araması | MLP ayarları | Parametre ile hiperparametre farkı nedir? |
| Ablasyon çalışması | Ön işleme etkisini ölçmek | Bir adımı kapatıp açmak neyi kanıtlar? |

### 1.2 Metni sayıya çevirme (NLP temelleri)

| Konu | Neden lazım | Derinlik |
|---|---|---|
| Tokenizasyon (kelimelere bölme) | Ön işlemenin ilk adımı | Boşluk ve noktalamaya göre bölmek yeterli |
| Durak sözcükler (stop words) | Ablasyon adımlarından biri | "ve, bir, bu, da, de..." neden çıkarılır, ne zaman zarar verir? |
| Kök bulma (stemming) ve lemmatizasyon farkı | Snowball kullanacaksın | Stemming kaba kesme yapar, lemmatizasyon sözlük kullanır |
| Türkçenin eklemeli yapısı | Projenin motivasyonu | "kitap, kitaplar, kitaplarımızdan" neden sözlüğü şişirir? |
| Kelime torbası (Bag of Words) | TF-IDF'nin temeli | Kelime sırası neden kaybolur, bu neden genelde sorun olmaz? |
| TF, IDF, TF-IDF | Özellik çıkarma | Formülü kağıt üzerinde 3 belgelik bir örnekte hesapla |
| L2 normalizasyonu | TF-IDF vektörlerinde standart | Uzun ve kısa metinleri neden eşitler? |
| Seyrek (sparse) vektörler | Bellek | 5.000 boyutlu vektörde neden çoğu değer 0'dır, nasıl saklanır? |
| Karakter n-gram | Opsiyonel deney | "kitap" → "kit", "ita", "tap" neden eklemeli dillerde işe yarar? |

**TF-IDF formülü** (raporda kullanacağın biçim):

```
tf(t, d)   = d belgesinde t kelimesinin geçme sayısı   (veya 1 + log(sayı))
idf(t)     = log( (1 + N) / (1 + df(t)) ) + 1          (N: eğitim belge sayısı, df: t'yi içeren eğitim belgesi sayısı)
tfidf(t,d) = tf(t, d) * idf(t)
sonra her belge vektörü L2 normuna bölünür.
```

Hangi varyantı seçtiğini raporda açıkça yaz; önemli olan tutarlı olmak.

### 1.3 Naive Bayes

| Konu | Derinlik |
|---|---|
| Bayes teoremi | P(sınıf \| metin) ∝ P(sınıf) · P(metin \| sınıf) |
| "Naive" varsayımı | Kelimeler birbirinden bağımsız varsayılır |
| Multinomial NB | Metin sınıflandırmada standart olan bu; [4] numaralı kaynak tam olarak bunu karşılaştırıyor |
| Laplace (add-one) yumuşatma | Sözlükte olup o sınıfın eğitim belgelerinde hiç geçmeyen kelime olasılığı 0 yapmasın (sözlükte hiç olmayan kelimeler zaten yok sayılır) |
| Log uzayında hesaplama | Çok küçük olasılıkları çarpınca `double` taşar (underflow); çarpım yerine log toplamı kullan |

Formül:

```
log P(c | d) ∝ log P(c) + Σ_t  sayı(t, d) · log P(t | c)
P(t | c)     = (c sınıfında t'nin toplam sayısı + 1) / (c sınıfındaki toplam kelime sayısı + |V|)
tahmin       = argmax_c log P(c | d)
```

Not: Klasik multinomial NB kelime **sayıları** ile çalışır. TF-IDF ile de çalıştırılabilir; ikisini de deneyip raporda belirtmek iyi bir ek bulgu olur.

### 1.4 Sinir ağları (MLP)

Bu kısım en çok zaman ayırman gereken yer. Kütüphane kullansan bile ne olduğunu anlaman gerekiyor; jüri bunu soracaktır.

| Konu | Öğrenince yapabilmen gereken |
|---|---|
| Nöron, ağırlık, bias | Tek nöronun çıktısını elle hesaplamak |
| Aktivasyon fonksiyonları: sigmoid, tanh, ReLU | Hangisinin ne zaman kullanıldığını açıklamak |
| Softmax | Çok sınıflı çıkışın olasılığa dönüşmesini açıklamak |
| Kayıp fonksiyonları: MSE ve çapraz entropi | Sınıflandırmada neden çapraz entropi tercih edilir? |
| İleri yayılım (forward pass) | Matris çarpımı olarak yazmak |
| Geri yayılım (backpropagation) | Zincir kuralıyla 1 gizli katmanlı ağın gradyanlarını türetmek |
| Gradyan inişi, SGD, mini-batch | Öğrenme hızının etkisini açıklamak |
| Epoch, öğrenme eğrisi | Eğitim/doğrulama kaybı grafiğini yorumlamak |
| Ağırlık başlatma (Xavier/He) | Ağırlıkları neden rastgele ve küçük başlatırız? |
| Erken durdurma (early stopping) | Aşırı öğrenmeyi durdurmak |
| (ops.) L2 düzenlileştirme, dropout | Aşırı öğrenme varsa ne yapılır? |

Önerilen öğrenme yolu: önce 3Blue1Brown'ın "Neural Networks" video serisi (sezgi), sonra Goodfellow kitabının 6. bölümü [1] (resmi tanımlar), sonra Rumelhart makalesi [2] (raporda alıntılıyorsun, en azından özetini oku). Ardından **kağıt üzerinde** 2 girişli, 2 gizli nöronlu, 2 çıkışlı minik bir ağın bir adım geri yayılımını hesapla. Bunu yapabiliyorsan C'de yazabilirsin.

### 1.5 Değerlendirme ölçütleri

| Ölçüt | Formül |
|---|---|
| Doğruluk (accuracy) | doğru tahmin / toplam |
| Kesinlik (precision), sınıf c için | TP / (TP + FP) |
| Duyarlılık (recall), sınıf c için | TP / (TP + FN) |
| F1 | 2 · P · R / (P + R) |
| Makro F1 | sınıfların F1 ortalaması (dengesiz veride doğruluktan daha dürüst) |
| Karışıklık matrisi | satır: gerçek sınıf, sütun: tahmin edilen sınıf |

Öğrenince cevaplayabilmen gereken soru: Veri %90 tek sınıfsa, hep o sınıfı söyleyen model doğruluk ve makro F1'de kaç alır?

### 1.6 C tarafında yeni olabilecek konular

| Konu | Neden lazım |
|---|---|
| UTF-8 kodlaması | "ç, ğ, ı, ö, ş, ü, İ" 2 bayttır; `tolower()` ve `char` bazlı döngü bunları bozar |
| Unicode ve Türkçe büyük/küçük harf kuralı | "I" → "ı", "İ" → "i" (İngilizcede I → i). ICU bunu `"tr"` yerel ayarıyla doğru yapar |
| ICU C API'si (`UChar`, `u_strFromUTF8`, `u_strToLower`, `u_isalpha`) | Türkçe küçük harf ve karakter sınıflandırma |
| Hash tablosu (uthash makroları) | Kelime → indeks sözlüğü |
| Dinamik dizi (realloc ile büyüyen) | Belge listesi, token listesi |
| Seyrek vektör temsili (indeks, değer) çiftleri | Bellek tasarrufu |
| İkili (binary) dosya G/Ç (`fwrite` / `fread`) | Vektörleri ve modelleri kaydetme |
| Sayısal kararlılık: log-sum-exp, softmax'ta max çıkarma | NB ve softmax'ta taşma |
| Tekrarlanabilir rastgelelik (`srand(seed)` veya kendi PRNG'n, Fisher-Yates karıştırma) | Aynı bölünme, aynı ağırlık başlatma |
| `getopt` ile komut satırı argümanları | Ön işleme adımlarını bayrakla açıp kapatmak |
| Makefile (kalıp kuralları, `pkg-config`) | Derleme |
| Valgrind (`memcheck`), `-fsanitize=address` | Bellek hataları |
| `clock_gettime` veya `time` | Eğitim süresini ölçüp raporlamak |

---

## 2. Kullanacağın kütüphaneler ve kurulum

Hepsi raporda adı geçen araçlar. Komutlar Ubuntu/Debian içindir; Windows kullanıyorsan **WSL2 + Ubuntu** kurmanı öneririm (Valgrind ve paketler orada sorunsuz). macOS için Homebrew karşılıkları parantez içinde.

| Kütüphane / araç | Ne için | Kurulum | Derleme bayrağı |
|---|---|---|---|
| **ICU** | Türkçe küçük harf, Unicode karakter sınıfları | `sudo apt install libicu-dev` (brew: `icu4c`) | `$(pkg-config --cflags --libs icu-uc icu-i18n)` |
| **FANN** | MLP sinir ağı | `sudo apt install libfann-dev` (brew: `fann`) | `$(pkg-config --cflags --libs fann)` veya `-lfann -lm` |
| **Snowball (libstemmer_c)** | Türkçe kök bulma | Kaynak koddan derle (aşağıda) | `-Ilibstemmer_c/include libstemmer_c/libstemmer.a` |
| **uthash** | Hash tablosu (sadece başlık dosyası) | `sudo apt install uthash-dev` veya `uthash.h`'yi projeye kopyala | yok |
| **gnuplot** | Grafikler | `sudo apt install gnuplot` | yok (ayrı program) |
| **Valgrind** | Bellek hatası kontrolü | `sudo apt install valgrind` (macOS'ta yok, `-fsanitize=address` kullan) | yok |
| **Git** | Sürüm takibi | `sudo apt install git` | yok |
| **GCC / Make** | Derleme | `sudo apt install build-essential pkg-config` | yok |

### Snowball libstemmer_c kurulumu

1. [snowballstem.org](https://snowballstem.org) → "Download" sayfasından **libstemmer_c** arşivini indir.
2. Arşivi `third_party/` altına aç, klasörde `make` çalıştır. `libstemmer.a` ve `stemwords` programı oluşur.
3. Deneme: `echo "kitaplarımızdan" | ./stemwords -l turkish` → bir kök çıktısı vermeli.
4. Kendi kodunda:

```c
#include "libstemmer.h"
struct sb_stemmer *st = sb_stemmer_new("turkish", "UTF_8");
const sb_symbol *kok = sb_stemmer_stem(st, (const sb_symbol *)"kitaplarımızdan", strlen("kitaplarımızdan"));
int uzunluk = sb_stemmer_length(st);
/* kok, bir sonraki stem çağrısına kadar geçerli; saklayacaksan kopyala */
sb_stemmer_delete(st);
```

### Her kütüphane için "merhaba" testi (kurulumu doğrula)

Projeye başlamadan önce `scratch/` klasöründe her biri için 10-20 satırlık bir program yaz ve derle:

- **ICU:** `"İSTANBUL IŞIK"` → `"istanbul ışık"` çıkmalı (`"tr"` yerel ayarıyla). Yerel ayarı `"en"` yapınca `"i̇stanbul işik"` çıktığını da gör ("İ" → "i" + birleşik nokta U+0307, "I" → "i"); farkı raporda gösterebilirsin.

```c
#include <unicode/ustring.h>
UChar ubuf[256], lower[256]; char out[512];
UErrorCode err = U_ZERO_ERROR;
u_strFromUTF8(ubuf, 256, NULL, "İSTANBUL IŞIK", -1, &err);
u_strToLower(lower, 256, ubuf, -1, "tr", &err);
u_strToUTF8(out, 512, NULL, lower, -1, &err);
/* her çağrıdan sonra U_FAILURE(err) kontrol et */
```

- **FANN:** Kütüphanenin örnekleri arasındaki XOR problemini eğit, çalıştığını gör.
- **uthash:** 5 kelimeyi ekle, say, bul, sil.
- **Snowball:** Yukarıdaki örnek.
- **gnuplot:** `plot sin(x)` ile PNG üret: `set terminal pngcairo; set output 'test.png'`.

### FANN hakkında bilmen gerekenler (sonradan sürpriz olmasın)

- FANN **yoğun (dense)** girdi bekler. 5.000 boyutlu vektör × 10.000 belge × 4 bayt ≈ 200 MB. Veri büyükse sözlüğü küçült veya veriyi parça parça ver.
- FANN'ın hazır **softmax + çapraz entropi** desteği yok; varsayılan kayıp MSE'dir. Çıkışlarda sigmoid + one-hot etiket kullanıp en büyük çıkışı (argmax) tahmin olarak alırsın. Bu çalışır ama ideal değildir.
- Eğitim veri formatı (`fann_read_train_from_file`):

```
<örnek_sayısı> <giriş_sayısı> <çıkış_sayısı>
<giriş değerleri, boşlukla ayrılmış>
<çıkış değerleri (one-hot)>
... (her örnek için iki satır)
```

  Veya bellekte `fann_create_train` ile doğrudan doldurabilirsin (dosya yazmaktan hızlı).
- Temel fonksiyonlar: `fann_create_standard`, `fann_set_activation_function_hidden/output`, `fann_set_learning_rate`, `fann_set_training_algorithm` (`FANN_TRAIN_INCREMENTAL` = SGD, `FANN_TRAIN_RPROP` varsayılan), `fann_train_epoch`, `fann_run`, `fann_save`, `fann_create_from_file`.
- **Seed:** `fann_create_standard` ağırlıkları saatten gelen seed ile başlatır, yani her çalıştırma farklı sonuç verir. Ağı oluşturduktan sonra `srand(seed)` ve `fann_randomize_weights` çağır (örnek: `scratch/hello_fann.c`).
- **Karar noktası:** FANN bellek ya da kayıp fonksiyonu yüzünden yetmezse raporda dediğin gibi eksik kısmı kendin yaz. 1 gizli katmanlı, softmax + çapraz entropili bir MLP C'de yaklaşık 300-400 satırdır. Bu, jüri gözünde de artıdır.

---

## 3. Proje yapısı

```
bitirme/
├── Makefile
├── README.md
├── include/            # .h dosyaları
├── src/
│   ├── main.c          # komut satırı arayüzü (alt komutlar: preprocess, train, eval ...)
│   ├── io.c            # veri okuma/yazma
│   ├── text.c          # UTF-8, ICU, temizleme, tokenizasyon
│   ├── stopwords.c
│   ├── stem.c          # Snowball sarmalayıcı
│   ├── split.c         # veri bölme
│   ├── vocab.c         # uthash sözlük
│   ├── tfidf.c
│   ├── sparse.c        # seyrek vektör yapısı
│   ├── nb.c            # Naive Bayes
│   ├── mlp.c           # FANN sarmalayıcı (veya kendi MLP'n)
│   ├── metrics.c
│   └── rng.c           # seed'li rastgele sayı üreteci
├── tests/              # küçük birim testleri
├── data/
│   ├── raw/            # indirilen veri (Git'e koyma, .gitignore)
│   ├── stopwords_tr.txt
│   └── splits/         # train/val/test indeksleri
├── models/             # kaydedilmiş modeller
├── results/            # CSV sonuçlar
├── scripts/            # gnuplot betikleri, deney çalıştırma betikleri
├── third_party/        # libstemmer_c
└── report/             # rapor ve sunum
```

Örnek Makefile iskeleti:

```make
CC      = gcc
CFLAGS  = -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Iinclude -Ithird_party/libstemmer_c/include \
          $(shell pkg-config --cflags icu-uc icu-i18n fann)
LDLIBS  = $(shell pkg-config --libs icu-uc icu-i18n fann) \
          third_party/libstemmer_c/libstemmer.a -lm
SRC     = $(wildcard src/*.c)
OBJ     = $(SRC:src/%.c=build/%.o)
BIN     = bin/tsinif

all: release
release: CFLAGS += -O2
release: $(BIN)
debug: CFLAGS += -O0 -g -fsanitize=address,undefined
debug: LDLIBS += -fsanitize=address,undefined
debug: $(BIN)

$(BIN): $(OBJ) | bin
	$(CC) $(OBJ) -o $@ $(LDLIBS)
build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@
bin build:
	mkdir -p $@

valgrind: CFLAGS += -O0 -g
valgrind: $(BIN)
	valgrind --leak-check=full --error-exitcode=1 ./$(BIN) eval --config tests/kucuk.cfg

clean:
	rm -rf build bin
.PHONY: all release debug valgrind clean
```

(`-D_POSIX_C_SOURCE` gerekli: `-std=c11` tek başına `getopt`, `clock_gettime`, `strdup` bildirimlerini gizler.)

(Üç mod aynı `build/` klasörünü paylaşır ve Make bayrak değişikliğini fark etmez. `release`, `debug` ve `valgrind` arasında geçerken **her seferinde** `make clean` yap; aksi halde eski bayraklarla derlenmiş nesneler kullanılır. Özellikle `valgrind` ile `-fsanitize=address` aynı ikilide birlikte çalışmaz.)

---

## 4. Adım adım geliştirme

Her adımda: **Öğren** (o adımdan önce), **Yap** (görevler), **Bitti sayılır** (kontrol noktası). Her adım bitince Git'e commit at ve bir etiket (tag) koy: `git tag adim-3`.

### Adım 0: Hazırlık ve veri seti seçimi

**Öğren:** 1.1 (ML temelleri), veri setlerini değerlendirme.

**Yap:**
- [x] Aday veri setleri bul ve karşılaştır. Örnek adaylar (erişimini ve lisansını kendin kontrol et):
  - **TTC-3600**: 6 kategorili (ekonomi, kültür-sanat, sağlık, siyaset, spor, teknoloji) 3.600 Türkçe haber. Küçük ve dengeli; başlamak için ideal.
  - **Interpress Turkish News Category**: yüz binlerce haber, çok sınıflı. Büyük; bellek konusunu gerçekten test eder.
  - Hugging Face veya Kaggle'daki Türkçe ürün yorumu / duygu analizi veri setleri (olumlu/olumsuz).
- [x] Her aday için not al: sınıf sayısı, örnek sayısı, sınıf dağılımı, ortalama metin uzunluğu, dosya formatı, lisans.
- [x] Danışmanınla görüş, birini seç. (Raporda bu kararı danışmanla vereceğini yazdın.)
- [x] Git deposunu ve klasör yapısını kur, `.gitignore`'a `data/raw/`, `build/`, `bin/` ekle.
- [x] 2. bölümdeki tüm kütüphaneleri kur, "merhaba" testlerini çalıştır.
- [x] Makefile'ı yaz; boş bir `main.c` derlensin.

**Bitti sayılır:** Veri seti seçildi ve `data/raw/` altında. `make release`, `make debug` ve `make valgrind` (aralarında `make clean` ile) çalışıyor. ICU testi "ı/i" farkını doğru gösteriyor.

### Adım 1: Veri okuma

**Öğren:** UTF-8, dinamik dizi, (CSV ise) tırnaklı alan ayrıştırma.

**Yap:**
- [x] Veri formatına göre okuyucu yaz (CSV, TSV veya klasör başına bir sınıf). Çıktı yapısı:

```c
typedef struct { char *metin; int etiket; } Belge;
typedef struct { Belge *b; size_t n, kap; char **sinif_adlari; int sinif_sayisi; } Veri;
```

- [x] Etiket adlarını tamsayıya eşle (ör. "spor" → 4).
- [x] Bozuk UTF-8 içeren satırları say ve atla (ICU `u_strFromUTF8` hata döndürür).
- [x] Bir `stats` alt komutu: sınıf başına belge sayısı, ortalama kelime sayısı. Bu tablo raporun "Veri seti" bölümüne girer.

**Bitti sayılır:** Tüm veri belleğe okunuyor, `stats` çıktısı veri setinin belgesindeki sayılarla tutuyor, Valgrind temiz.

### Adım 2: Ön işleme

**Öğren:** 1.2 (tokenizasyon, durak sözcük, kök bulma), ICU API.

**Yap:**
- [x] `text_normalize()`: UTF-8 → `UChar` → `u_strToLower(..., "tr", ...)` → UTF-8.
- [x] `text_tokenize()`: karakter karakter dolaş (`U16_NEXT` makrosu veya UTF-8 üzerinde `U8_NEXT`). `u_isalpha()` olmayan her karakteri ayırıcı say; böylece noktalama ve sayılar düşer. 1 harfli tokenları at.
  - Kesme işaretine dikkat: `"İSTANBUL'da"` düz bölünürse `"da"` ayrı token olur ve bağlaç "da" ile karışır. Harften sonra gelen kesme işaretinde (`'` ve `’`) kelimenin geri kalanını ekle birlikte at: `"istanbul'da"` → `"istanbul"`, `"2023'te"` → (hiçbir şey).
- [x] Durak sözcük listesi: hazır bir Türkçe liste bul (ör. GitHub'daki "turkish stopwords" listeleri), `data/stopwords_tr.txt` olarak kaydet, uthash kümesine yükle.
- [x] Snowball ile kök bulma sarmalayıcısı.
- [x] Her adım bir bayrakla açılıp kapanabilsin. Bu ablasyon deneyleri için **zorunlu**:

```c
typedef struct { int kucuk_harf; int durak_cikar; int kok_bul; int char_ngram; } OnIslemeAyari;
```

- [x] Birim testi: `"Kitaplarımızdan BİRİ, 2023'te İSTANBUL'da çıktı!"` girişi için her ayar kombinasyonunun beklenen çıktısını elle yaz ve test et.

**Bitti sayılır:** Test cümlesinde Türkçe karakterler bozulmuyor, "İ/I" doğru dönüşüyor, bayraklar beklendiği gibi çalışıyor. 10 rastgele belgenin ön işlenmiş halini gözle kontrol ettin.

### Adım 3: Veri bölme

**Öğren:** Katmanlı bölme, Fisher-Yates karıştırma, seed.

Bölme, Adım 1'de okunan **ham belge indeksleri** üzerinde yapılır; ön işleme ayarından bağımsızdır. Böylece ablasyonda her ön işleme ayarı aynı bölünmeyi kullanır. (Ön işleme sonrası boş kalan belge olursa bölünmeden çıkarma; boş vektör olarak kalsın.)

**Yap:**
- [x] Kendi küçük PRNG'ni yaz (ör. xorshift64 veya splitmix64). `rand()` platformdan platforma değiştiği için tekrarlanabilirlik açısından daha güvenli.
- [x] Her sınıfın belgelerini ayrı karıştır, %70 / %15 / %15 böl, birleştir.
- [x] Bölünmüş indeksleri `data/splits/seed42_train.txt` vb. olarak kaydet. **Bundan sonra tüm deneyler bu dosyaları okur, bir daha bölme yapılmaz.**

**Bitti sayılır:** Aynı seed iki çalıştırmada birebir aynı dosyaları üretiyor, sınıf oranları üç kümede de aynı (±%1).

### Adım 4: Sözlük ve TF-IDF

**Öğren:** 1.2 (BoW, TF-IDF, L2 normu, seyrek vektör), uthash.

**Yap:**
- [x] uthash ile kelime → (indeks, toplam sayı, belge frekansı) tablosu. **Yalnızca eğitim belgelerini** dolaş.
- [x] En sık N kelimeyi seç (`HASH_SORT`), N bir parametre olsun (2.000 / 5.000 / 10.000 dene). Çok nadir (ör. 2'den az belgede geçen) kelimeleri at.
- [x] IDF'yi eğitim belgelerinden hesapla.
- [x] Seyrek vektör yapısı:

```c
typedef struct { int *idx; float *val; int nnz; } SeyrekVektor;  /* nnz: sıfır olmayan eleman sayısı */
```

- [x] Her belgeyi (eğitim, doğrulama, test) bu sözlük ve IDF ile vektöre çevir; sözlükte olmayan kelimeleri yok say. L2 ile normalize et; normu 0 olan (tüm kelimeleri sözlük dışı) belgede bölme yapma, sıfır vektör olarak bırak.
- [x] Sözlüğü, IDF'yi ve vektörleri ikili dosyaya kaydet; tekrar yüklenince aynı sonucu verdiğini test et.
- [x] 3 belgelik elle hesapladığın örnekle TF-IDF kodunu doğrula.

**Bitti sayılır:** Elle hesaplanan örnek tutuyor. Test verisi sözlük/IDF hesabına hiç girmiyor (kodu okuyarak kendine kanıtla). Bellek kullanımı makul (`/usr/bin/time -v` ile "Maximum resident set size" bak).

### Adım 5: Ölçüt modülü

Modellerden önce yazılır ki her model aynı kodla ölçülsün.

**Öğren:** 1.5.

**Yap:**
- [x] `confusion_matrix(gercek[], tahmin[], n, k)` → k×k matris.
- [x] Bu matristen doğruluk, sınıf başına P/R/F1, makro F1.
- [x] Sonuçları CSV'ye yaz (`results/<deney_adi>.csv`) ve terminale tablo olarak bas.
- [x] Elle hesaplanmış 10 örneklik bir durumla test et. Sıfıra bölme durumunu (hiç tahmin edilmeyen sınıf) ele al.

**Bitti sayılır:** Test geçiyor, karışıklık matrisi gnuplot'un okuyabileceği formatta kaydediliyor.

### Adım 6: Temel model, Naive Bayes

**Öğren:** 1.3.

**Yap:**
- [x] Eğitim: sınıf önselleri `log P(c)` ve `log P(t|c)` tabloları (Laplace yumuşatmalı).
- [x] Tahmin: her sınıf için log skoru topla, argmax al.
- [x] İki girdi türüyle dene: ham kelime sayıları ve TF-IDF.
- [x] Doğrulama kümesinde ölç, sonuçları kaydet.
- [x] Modeli dosyaya kaydet/yükle.

**Bitti sayılır:** Doğrulama sonuçları tablosu var. Bu senin **temel çizgin**. Rastgele tahminden (1 / sınıf sayısı) ve hep en kalabalık sınıfı söyleyen modelden (çoğunluk sınıfı oranı; dengesiz veride bu daha yüksektir) belirgin şekilde iyi olmalı; değilse önceki adımlarda bir hata vardır. Sonuçları danışmanına göster.

### Adım 7: Sinir ağı, ilk çalışan sürüm

**Öğren:** 1.4'ün tamamı, 2. bölümdeki FANN notları.

**Yap:**
- [x] Seyrek TF-IDF vektörlerini FANN'ın yoğun `fann_type` dizilerine çevir (`fann_create_train` ile bellekte).
- [x] Ağ: giriş = N, 1 gizli katman (ör. 128 nöron, sigmoid veya ReLU), çıkış = sınıf sayısı (sigmoid), etiketler one-hot.
- [x] `fann_set_training_algorithm(ann, FANN_TRAIN_INCREMENTAL)` ve bir öğrenme hızıyla başla. Rastgele başlatmayı tekrarlanabilir yap: FANN ağı oluştururken kendi seed'ini (zaman) atar, bu yüzden `fann_create_standard`'dan **sonra** `srand(seed)` çağırıp ardından `fann_randomize_weights(ann, -0.1, 0.1)` ile ağırlıkları yeniden başlat.
- [x] Her epoch sonunda eğitim ve doğrulama kaybını/doğruluğunu `results/mlp_log.csv`'ye yaz.
- [x] **Karar ver:** FANN bellek, hız veya kayıp fonksiyonu yüzünden yetiyor mu? Yetmiyorsa:
  - [x] `mlp.c` içinde kendi MLP'ni yaz: ileri yayılım (seyrek giriş × ağırlık matrisi, hızlıdır), ReLU, softmax (max çıkararak), çapraz entropi, geri yayılım, mini-batch SGD.
  - [x] **Gradyan kontrolü:** küçük bir ağda sayısal türev (`(L(w+ε) - L(w-ε)) / 2ε`) ile analitik gradyanı karşılaştır. Fark ~1e-6 altında olmalı. Bunu yapmadan kendi geri yayılımına güvenme.

**Karar:** FANN yerine kendi MLP'miz (`src/mlp.c`, `src/layer.c`, `src/layer_pass.c`) kullanılıyor. Aynı veri ve 128 nöronla FANN epoch başına yaklaşık 1,4 sn, kendi kodumuz ölçüm dahil yaklaşık 0,07 sn sürüyor, çünkü FANN belgede geçmeyen kelimeleri de (yoğun girdi) hesaplıyor. FANN'da softmax + çapraz entropi de yok. FANN denemesi: `scratch/fann_mlp.c`. Log dosyası her deney için ayrıdır: `results/<deney>_log.csv`.

**Bitti sayılır:** Kayıp epoch'lar boyunca düşüyor. Model 50-100 belgelik küçük bir alt kümeyi neredeyse ezberleyebiliyor (bu, kodun öğrenebildiğinin en basit kanıtı). Doğrulama sonucu Naive Bayes'e yakın.

### Adım 8: Sinir ağı ayarı ve öğrenme eğrileri

**Öğren:** Hiperparametre araması, erken durdurma, öğrenme eğrisi yorumu.

Arama sabit bir ön işleme ayarıyla yapılır (öneri: Tablo 1, satır 5 — tüm adımlar açık). Hangi ayarı kullandığını raporda yaz; Adım 9'daki ablasyonda MLP bu ayara göre seçilmiş hiperparametrelerle çalışacağı için bu bir kısıttır.

**Yap:**
- [x] Izgara araması: gizli katman sayısı {1, 2}, nöron sayısı {64, 128, 256}, öğrenme hızı {0,1; 0,01; 0,001}. Her kombinasyon için **yalnızca doğrulama** sonucunu kaydet.
- [x] Erken durdurma: doğrulama kaybı K epoch iyileşmezse dur, en iyi epoch'un ağırlıklarını sakla.
- [x] Deneyleri tek tek elle değil, `scripts/grid.sh` gibi bir betikle çalıştır.
- [x] gnuplot betiği: epoch'a göre eğitim/doğrulama kaybı ve doğruluk grafikleri.
- [x] En iyi ayarı seç ve **dondur**. Bundan sonra MLP ayarlarına dokunma.

**Sonuç:** 1 gizli katman, 256 nöron, hız 0,1, sabır 10. Tablo ve yorum: `report/mlp_ayar.md`.

**Bitti sayılır:** Ayar tablosu, öğrenme eğrisi grafikleri ve `models/mlp_best.bin` hazır. Grafiklerde aşırı öğrenme olup olmadığını bir paragrafla açıklayabiliyorsun.

### Adım 9: Karşılaştırma, ablasyon ve hata analizi

**Öğren:** Ablasyon tasarımı, karışıklık matrisi yorumu.

**Yap:**
- [x] **Ablasyon (doğrulama kümesinde):** 5. bölümdeki tabloyu doldur. Her ön işleme ayarında sözlük, IDF ve modeller **yeniden** eğitilir.
- [x] **(Zaman kalırsa) Karakter n-gram (doğrulama kümesinde):** kelime yerine 3-5 karakterlik parçaları özellik olarak kullan (ör. `"_kit"`, `"kita"`, `"itap"`). Sözlük çok büyür, N'yi sınırla. En iyi kelime tabanlı modelle karşılaştır. Bu deney test değerlendirmesinden **önce** yapılmalı; aksi halde test sonucunu gördükten sonra yeni bir seçim yapmış olursun.
- [x] Tüm seçimleri (ön işleme ayarı, özellik türü, MLP ayarları) **dondur**.
- [x] **Son değerlendirme (test kümesinde, bir kez):** dondurulmuş ayarla Naive Bayes ve MLP'yi test kümesinde ölç. Bundan sonra hiçbir ayar değiştirilmez.
- [x] Eğitim süresi, tahmin süresi ve bellek kullanımını da tabloya ekle (C ile hızlı program yazmak raporda hedeflerinden biri).
- [x] Mümkünse 3 farklı seed ile tekrarla (her seed için ayrı bölünme dosyası ve ağırlık başlatma; ayarlar dondurulmuş haliyle, tüm modeller aynı seed'lerle), ortalama ± standart sapma raporla. Bu, ayar seçimi değil yalnızca ölçümün tekrarıdır.
- [x] Karışıklık matrislerini gnuplot ile ısı haritası olarak çiz.
- [x] **Hata analizi:** en çok karışan 2-3 sınıf çiftinden 15-20 yanlış örnek seç. Her biri için nedenini not al (belirsiz metin, yanlış etiket, kısa metin, ortak kelimeler, kök bulucunun hatası...). Kategorilere ayırıp say. Buradan çıkan fikirleri modele uygulama; "gelecek çalışmalar"a yaz.

**Sonuç:** seçilen ön işleme küçük harf + kök bulma. Testte (seed 42) makro F1: Naive Bayes 0,924, MLP 0,934; fark istatistiksel olarak anlamlı değil. Plan: `report/deney_plani.md`, tablolar ve hata analizi: `report/sonuclar.md`.

**Bitti sayılır:** Rapora girecek her tablo ve grafik `results/` altında ve tek bir betikle (`scripts/run_all.sh`) baştan üretilebiliyor.

### Adım 10: Temizlik ve teslim hazırlığı

**Yap:**
- [x] Tüm fonksiyonlara kısa açıklama yorumları.
- [x] README: kurulum, derleme, örnek komutlar, sonuçların nasıl yeniden üretileceği.
- [x] Son Valgrind kontrolü (0 hata, 0 sızıntı).
- [x] `-Wall -Wextra` uyarılarını sıfırla.
- [x] Demo komutu: `./bin/tsinif predict "Galatasaray dün akşam deplasmanda kazandı"` → "spor". Tahmin için ağ dosyası tek başına yetmez: eğitimdeki sözlük, IDF değerleri, sınıf adları ve ön işleme ayarı da yüklenmeli (hepsini `vocab.bin` gibi tek bir dosyada sakla) ve metne eğitimdekiyle **aynı** ön işleme uygulanmalı.

**Karar:** Ağ, sözlük, sınıf adları ve ön işleme ayarı ayrı dosyalar yerine tek dosyada (`models/mlp_best.bin`). Ayrı dosyalarda iki farklı sözlük aynı boyda (5000) olabiliyor ve uyuşmazlık fark edilmeden yanlış tahmine yol açabilirdi. Modeli `scripts/demo_model.sh` üretir (Adım 9'daki son ayar). `predict`, 486 test haberinin hepsinde Adım 9'daki tahminlerin aynısını verdi.

**Bitti sayılır:** Temiz bir makinede README'yi takip eden biri projeyi derleyip sonuçları üretebiliyor.

### Adım 11: Rapor ve sunum

6. bölümdeki iskeleti kullan. Sunumda canlı demo + 1 karşılaştırma tablosu + 1 karışıklık matrisi + 1 öğrenme eğrisi + hata analizinden 2-3 ilginç örnek yeterli.

---

## 5. Deney planı

Doldurman gereken tablolar (raporun "Deneyler" bölümünün iskeleti):

**Tablo 1: Ablasyon (doğrulama, makro F1)**

| # | Küçük harf (ICU tr) | Durak sözcük | Kök bulma | Sözlük boyutu | NB | MLP |
|---|---|---|---|---|---|---|
| 1 | hayır | hayır | hayır | | | |
| 2 | evet | hayır | hayır | | | |
| 3 | evet | evet | hayır | | | |
| 4 | evet | hayır | evet | | | |
| 5 | evet | evet | evet | | | |
| 6 | evet (ICU yerine C `tolower`) | evet | evet | | | |

Satır 6 isteğe bağlıdır ama yanlış küçük harf dönüşümünün etkisini gösteren güzel bir Türkçeye özgü bulgu olur.

**Tablo 2: MLP hiperparametre araması (doğrulama)** — katman, nöron, öğrenme hızı, en iyi epoch, doğruluk, makro F1.

**Tablo 3: Son karşılaştırma (test, bir kez)** — model, doğruluk, makro F1, eğitim süresi, bellek.

**Tablo 4 (ops.): Kelime ve karakter n-gram karşılaştırması (doğrulama; Tablo 3'ten önce doldurulur).**

**Grafikler:** öğrenme eğrileri, karışıklık matrisleri (NB ve MLP), sözlük boyutu ile başarı ilişkisi.

---

## 6. Bitirme raporu iskeleti

1. **Giriş:** problem, Türkçenin zorluğu, amaçlar (öneri raporundaki 4 hedef).
2. **Literatür:** metin sınıflandırma, TF-IDF [3], Naive Bayes [4], MLP ve geri yayılım [1], [2], Türkçe metin sınıflandırma çalışmaları.
3. **Yöntem:** veri seti, ön işleme, özellik çıkarma, modeller, değerlendirme yöntemi, adil karşılaştırma önlemleri (seed, sızıntı önleme).
4. **Uygulama:** C mimarisi, kullanılan kütüphaneler ve neden, UTF-8 ve bellek konusundaki çözümler, FANN deneyimi.
5. **Deneyler ve sonuçlar:** 5. bölümdeki tablolar ve grafikler.
6. **Hata analizi.**
7. **Tartışma ve kısıtlar:** neyin işe yaradığı, neyin yaramadığı, nedenleri.
8. **Sonuç ve gelecek çalışmalar:** ör. kelime gömmeleri (word2vec), daha iyi Türkçe morfolojik analizci (Zemberek), transformer modelleri.
9. **Kaynaklar.**

---

## 7. Kaynaklar

**Raporunda alıntıladıkların (mutlaka oku):**

1. Goodfellow, Bengio, Courville, *Deep Learning* (2016). Ücretsiz çevrimiçi sürümü var (deeplearningbook.org). Özellikle Bölüm 5 (ML temelleri) ve Bölüm 6 (ileri beslemeli ağlar).
2. Rumelhart, Hinton, Williams (1986), "Learning representations by back-propagating errors".
3. Salton & Buckley (1988), "Term-weighting approaches in automatic text retrieval".
4. McCallum & Nigam (1998), "A comparison of event models for Naive Bayes text classification".
5. Nissen (2003), FANN raporu. Ayrıca FANN'ın resmi belgeleri ve örnekleri.
6. Snowball: snowballstem.org (Türkçe algoritmanın açıklaması da sitede var).

**Ek, öğrenmeyi kolaylaştıran kaynaklar:**

- Jurafsky & Martin, *Speech and Language Processing* (ücretsiz taslak çevrimiçi): Bölüm 4 (Naive Bayes ve metin sınıflandırma, değerlendirme ölçütleri), Bölüm 6-7 (vektör temsilleri ve sinir ağları). Bu proje için en uygun ders kitabı.
- 3Blue1Brown, "Neural Networks" YouTube serisi: sinir ağı ve geri yayılım sezgisi.
- Michael Nielsen, *Neural Networks and Deep Learning* (ücretsiz çevrimiçi kitap): geri yayılımı adım adım türetir, kendi MLP'ni yazacaksan çok faydalı.
- ICU User Guide: "Case Mappings" ve "Strings" bölümleri.
- uthash User Guide (troydhanson.github.io/uthash).
- gnuplot belgeleri: `heatmap` ve `plot ... with lines` örnekleri.
- Türkçe metin sınıflandırma üzerine güncel makaleler için Google Scholar'da "Turkish text classification", "Türkçe metin sınıflandırma TF-IDF" araması; literatür bölümü için 4-5 Türkçe çalışma yeterli.

---

## 8. Sık yapılan hatalar

- **`tolower()` ile Türkçe küçük harf:** "İ" ve Türkçe karakterleri bozar. Her zaman ICU + `"tr"`.
- **Bayt bazlı döngüde Türkçe harfi ikiye bölmek:** tokenizasyonu karakter bazlı yap.
- **Sözlüğü veya IDF'yi tüm veriden hesaplamak:** veri sızıntısı. Sonuçlar şüpheli derecede iyi çıkar.
- **Test verisine birden fazla bakmak:** her bakış, bilinçsizce modeli teste uydurmaktır.
- **Her deneyde veriyi yeniden bölmek:** modeller farklı verilerle ölçülmüş olur, karşılaştırma geçersizleşir.
- **NB'de olasılıkları çarpmak:** underflow. Log topla.
- **Softmax'ta `exp()` taşması:** önce en büyük değeri çıkar.
- **Kendi geri yayılımını gradyan kontrolü yapmadan kullanmak.**
- **Ön işleme adımlarını sabit kodlamak:** ablasyon için her biri bayrakla açılıp kapanmalı.
- **Sadece doğruluk raporlamak:** sınıflar dengesizse makro F1 ve karışıklık matrisi şart.
- **Deneyleri elle çalıştırmak:** betikle çalıştır, sonuçları CSV'ye yaz. Rapor yazarken her sayının nereden geldiğini bilmen gerekecek.
- **Commit atmamak:** her adımın sonunda commit ve tag.
