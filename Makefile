NAME		= bin/tsinif
DEBUG_NAME	= bin/tsinif_debug

# Yeni bir .c dosyası ekleyince adını buraya da yaz.
SRC			= src/main.c

OBJ			= $(SRC:src/%.c=build/release/%.o)
DEBUG_OBJ	= $(SRC:src/%.c=build/debug/%.o)
DEP			= $(OBJ:.o=.d) $(DEBUG_OBJ:.o=.d)

# -MMD -MP: bir .h değişince onu kullanan .c dosyaları yeniden derlenir.
CC			= gcc
CFLAGS		= -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -g -MMD -MP \
			  -Iinclude
RELEASE_FLAGS	= -O2
DEBUG_FLAGS	= -O0 -fsanitize=address,undefined

# ICU, FANN ve libstemmer kodda kullanılmaya başlayınca buraya eklenecek.
LDLIBS		=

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

# Örnek: make valgrind ARGS="eval --config tests/kucuk.cfg"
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

.PHONY: all release debug valgrind norm clean fclean re
