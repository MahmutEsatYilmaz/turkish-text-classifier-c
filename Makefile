NAME		= bin/tsinif
DEBUG_NAME	= bin/tsinif_debug

# Yeni bir .c dosyası ekleyince adını buraya da yaz.
SRC			= src/main.c \
			  src/activation.c \
			  src/binary.c \
			  src/char_ngram.c \
			  src/class_names.c \
			  src/command_mlp.c \
			  src/command_naive_bayes.c \
			  src/command_predict.c \
			  src/command_preprocess.c \
			  src/command_split.c \
			  src/command_stats.c \
			  src/command_test.c \
			  src/command_vectorize.c \
			  src/confusion.c \
			  src/dataset.c \
			  src/duplicates.c \
			  src/early_stop.c \
			  src/evaluate.c \
			  src/evaluation.c \
			  src/experiment.c \
			  src/experiment_report.c \
			  src/feature_set.c \
			  src/feature_set_file.c \
			  src/html_entity.c \
			  src/io.c \
			  src/layer.c \
			  src/layer_pass.c \
			  src/loader.c \
			  src/lowercase.c \
			  src/metrics.c \
			  src/mlp.c \
			  src/mlp_copy.c \
			  src/mlp_file.c \
			  src/mlp_options.c \
			  src/naive_bayes.c \
			  src/naive_bayes_file.c \
			  src/preprocess.c \
			  src/preprocess_file.c \
			  src/report.c \
			  src/report_file.c \
			  src/result_file.c \
			  src/rng.c \
			  src/shingles.c \
			  src/sparse.c \
			  src/split.c \
			  src/split_file.c \
			  src/stats.c \
			  src/stem.c \
			  src/stopwords.c \
			  src/text.c \
			  src/text_model.c \
			  src/text_model_file.c \
			  src/tfidf.c \
			  src/timer.c \
			  src/tokenizer.c \
			  src/tokens.c \
			  src/trainer.c \
			  src/vectorizer.c \
			  src/vocab.c \
			  src/vocab_file.c \
			  src/vocab_select.c

# Her test dosyası ayrı bir programdır (kendi main'i vardır).
TEST_SRC	= tests/test_early_stop.c \
			  tests/test_loader.c \
			  tests/test_metrics.c \
			  tests/test_mlp.c \
			  tests/test_mlp_file.c \
			  tests/test_naive_bayes.c \
			  tests/test_preprocess.c \
			  tests/test_split.c \
			  tests/test_text_model.c \
			  tests/test_tfidf.c \
			  tests/test_vocab.c

STEMMER_DIR	= third_party/libstemmer_c
STEMMER		= $(STEMMER_DIR)/libstemmer.a

OBJ			= $(SRC:src/%.c=build/release/%.o)
DEBUG_OBJ	= $(SRC:src/%.c=build/debug/%.o)
TEST_OBJ	= $(TEST_SRC:tests/%.c=build/tests/%.o)
TEST_BIN	= $(TEST_SRC:tests/%.c=bin/%)
TESTED_OBJ	= $(filter-out build/debug/main.o,$(DEBUG_OBJ))
DEP			= $(OBJ:.o=.d) $(DEBUG_OBJ:.o=.d) $(TEST_OBJ:.o=.d)

# -MMD -MP: bir .h değişince onu kullanan .c dosyaları yeniden derlenir.
CC			= gcc
CFLAGS		= -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -g -MMD -MP \
			  -Iinclude -isystem $(STEMMER_DIR)/include \
			  $(shell pkg-config --cflags icu-uc)
RELEASE_FLAGS	= -O3
DEBUG_FLAGS	= -O0 -fsanitize=address,undefined

# FANN yalnızca scratch/ içindeki denemelerde kullanılır.
LDLIBS		= $(STEMMER) $(shell pkg-config --libs icu-uc) -lm

all: $(NAME)

release: all

debug: $(DEBUG_NAME)

$(STEMMER):
	$(MAKE) -C $(STEMMER_DIR) libstemmer.a

$(NAME): $(OBJ) $(STEMMER)
	@mkdir -p $(@D)
	$(CC) $(OBJ) -o $@ $(LDLIBS)

$(DEBUG_NAME): $(DEBUG_OBJ) $(STEMMER)
	@mkdir -p $(@D)
	$(CC) $(DEBUG_FLAGS) $(DEBUG_OBJ) -o $@ $(LDLIBS)

build/release/%.o: src/%.c Makefile
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) -c $< -o $@

build/debug/%.o: src/%.c Makefile
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -c $< -o $@

build/tests/%.o: tests/%.c Makefile
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -c $< -o $@

$(TEST_BIN): bin/%: build/tests/%.o $(TESTED_OBJ) $(STEMMER)
	@mkdir -p $(@D)
	$(CC) $(DEBUG_FLAGS) $< $(TESTED_OBJ) -o $@ $(LDLIBS)

test: $(TEST_BIN)
	@set -e; for program in $(TEST_BIN); do ./$$program; done

# Örnek: make valgrind ARGS="stats data/raw/ttc3600"
valgrind: $(NAME)
	valgrind --leak-check=full --error-exitcode=1 ./$(NAME) $(ARGS)

norm:
	scripts/norminette src include tests

clean:
	rm -rf build

fclean: clean
	rm -rf bin
	$(MAKE) -C $(STEMMER_DIR) clean

re: fclean
	$(MAKE) all

-include $(DEP)

.PHONY: all release debug test valgrind norm clean fclean re
