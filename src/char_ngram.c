#include "char_ngram.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_LENGTH 3
#define MAX_LENGTH 5

/* UTF-8'de bir harf birkaç bayttır; 10xxxxxx ile başlayanlar devam baytıdır. */
static const char	*next_character(const char *text)
{
	text++;
	while ((*text & 0xC0) == 0x80)
		text++;
	return (text);
}

/* start'taki harfle başlayan 3, 4 ve 5 harflik parçaları ekler. */
static int	add_from(const char *start, t_tokens *ngrams)
{
	const char	*end;
	int			length;

	end = start;
	length = 0;
	while (*end && length < MAX_LENGTH)
	{
		end = next_character(end);
		length++;
		if (length >= MIN_LENGTH && !tokens_add(ngrams, start, end - start))
			return (0);
	}
	return (1);
}

/* "kitap" -> "_kitap_" -> "_ki", "_kit", "_kita", "kit", ... "_" kelimenin */
/* başını ve sonunu gösterir. */
static int	add_word(const char *word, t_tokens *ngrams)
{
	const char	*start;
	char		*marked;
	size_t		size;
	int			ok;

	size = strlen(word) + 3;
	marked = malloc(size);
	if (!marked)
		return (0);
	snprintf(marked, size, "_%s_", word);
	ok = 1;
	start = marked;
	while (ok && *start)
	{
		ok = add_from(start, ngrams);
		start = next_character(start);
	}
	free(marked);
	return (ok);
}

/* Kelimeleri karakter n-gram'larıyla değiştirir. Bellek yetmezse 0 döner. */
int	char_ngram_tokens(t_tokens *tokens)
{
	t_tokens	ngrams;
	size_t		i;

	tokens_init(&ngrams);
	i = 0;
	while (i < tokens->count)
	{
		if (!add_word(tokens->items[i], &ngrams))
		{
			tokens_free(&ngrams);
			return (0);
		}
		i++;
	}
	tokens_free(tokens);
	*tokens = ngrams;
	return (1);
}
