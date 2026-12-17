NAME		= bin/tsinif
DEBUG_NAME	= bin/tsinif_debug

# Yeni bir .c dosyası ekleyince adını buraya da yaz.
SRC			= src/main.c \
			  src/dataset.c \
			  src/io.c \
			  src/loader.c \
			  src/stats.c \
			  src/text.c

# Her test dosyası ayrı bir programdır (kendi main'i vardır).
TEST_SRC	= tests/test_loader.c

OBJ			= $(SRC:src/%.c=build/release/%.o)
DEBUG_OBJ	= $(SRC:src/%.c=build/debug/%.o)
TEST_OBJ	= $(TEST_SRC:tests/%.c=build/tests/%.o)
TEST_BIN	= $(TEST_SRC:tests/%.c=bin/%)
TESTED_OBJ	= $(filter-out build/debug/main.o,$(DEBUG_OBJ))
DEP			= $(OBJ:.o=.d) $(DEBUG_OBJ:.o=.d) $(TEST_OBJ:.o=.d)

# -MMD -MP: bir .h değişince onu kullanan .c dosyaları yeniden derlenir.
CC			= gcc
CFLAGS		= -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -g -MMD -MP \
			  -Iinclude $(shell pkg-config --cflags icu-uc)
RELEASE_FLAGS	= -O2
DEBUG_FLAGS	= -O0 -fsanitize=address,undefined

# FANN ve libstemmer kodda kullanılmaya başlayınca buraya eklenecek.
LDLIBS		= $(shell pkg-config --libs icu-uc)

all: $(NAME)

release: all

debug: $(DEBUG_NAME)

$(NAME): $(OBJ)
	@mkdir -p $(@D)
	$(CC) $(OBJ) -o $@ $(LDLIBS)

$(DEBUG_NAME): $(DEBUG_OBJ)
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

$(TEST_BIN): bin/%: build/tests/%.o $(TESTED_OBJ)
	@mkdir -p $(@D)
	$(CC) $(DEBUG_FLAGS) $^ -o $@ $(LDLIBS)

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

re: fclean
	$(MAKE) all

-include $(DEP)

.PHONY: all release debug test valgrind norm clean fclean re
