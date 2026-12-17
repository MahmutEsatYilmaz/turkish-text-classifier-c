#include <stdio.h>
#include <stdlib.h>
#include "hello_uthash.h"

/* Kelime tabloda varsa sayısını artırır, yoksa ekler; hata olursa 0 döner. */
static int	add_word(t_word **table, const char *text)
{
	t_word	*word;

	HASH_FIND_STR(*table, text, word);
	if (!word)
	{
		word = calloc(1, sizeof(t_word));
		if (!word)
			return (0);
		snprintf(word->text, WORD_SIZE, "%s", text);
		HASH_ADD_STR(*table, text, word);
	}
	word->count++;
	return (1);
}

/* Kelimenin sayısını döndürür, tabloda yoksa 0. */
static int	get_count(t_word *table, const char *text)
{
	t_word	*word;

	HASH_FIND_STR(table, text, word);
	if (!word)
		return (0);
	return (word->count);
}

static void	delete_word(t_word **table, const char *text)
{
	t_word	*word;

	HASH_FIND_STR(*table, text, word);
	if (!word)
		return ;
	HASH_DEL(*table, word);
	free(word);
}

static void	clear_table(t_word **table)
{
	while (*table)
		delete_word(table, (*table)->text);
}

/* Beş farklı kelime ekler, birini iki kez sayar, birini siler. */
int	main(void)
{
	const char	*words[] = {"çay", "ığdır", "kitap", "spor", "şeker", "çay"};
	t_word		*table;
	size_t		i;
	int			ok;

	table = NULL;
	ok = 1;
	i = 0;
	while (i < sizeof(words) / sizeof(words[0]))
		ok &= add_word(&table, words[i++]);
	printf("kelime: %u, çay: %d\n", HASH_COUNT(table), get_count(table, "çay"));
	ok &= HASH_COUNT(table) == 5 && get_count(table, "çay") == 2;
	delete_word(&table, "spor");
	printf("silince: %u, spor: %d\n", HASH_COUNT(table),
		get_count(table, "spor"));
	ok &= HASH_COUNT(table) == 4 && get_count(table, "spor") == 0;
	clear_table(&table);
	return (!ok);
}
