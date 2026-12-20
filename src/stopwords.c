#include "stopwords.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Kelimeyi kümeye ekler (zaten varsa dokunmaz); bellek yetmezse 0 döner. */
static int	add_stopword(t_stopword **stopwords, const char *text)
{
	t_stopword	*entry;

	HASH_FIND_STR(*stopwords, text, entry);
	if (entry)
		return (1);
	entry = calloc(1, sizeof(*entry));
	if (!entry)
		return (0);
	entry->text = strdup(text);
	if (!entry->text)
	{
		free(entry);
		return (0);
	}
	HASH_ADD_KEYPTR(hh, *stopwords, entry->text, strlen(entry->text), entry);
	return (1);
}

/* Her satırda bir kelime bulunan dosyayı okur; '#' ile başlayan satırlar */
/* açıklamadır. Hata olursa veya dosyada kelime yoksa NULL döner. */
t_stopword	*stopwords_load(const char *path)
{
	t_stopword	*stopwords;
	char		*content;
	char		*line;
	char		*rest;
	size_t		size;

	content = io_read_file(path, &size);
	if (!content)
		return (NULL);
	stopwords = NULL;
	line = strtok_r(content, "\r\n", &rest);
	while (line)
	{
		if (line[0] != '#' && !add_stopword(&stopwords, line))
		{
			stopwords_free(&stopwords);
			break ;
		}
		line = strtok_r(NULL, "\r\n", &rest);
	}
	free(content);
	if (!stopwords)
		fprintf(stderr, "%s: durak sözcükler yüklenemedi\n", path);
	return (stopwords);
}

/* Durak sözcükleri listeden çıkarır, kalanların sırası değişmez. */
void	stopwords_remove(t_stopword *stopwords, t_tokens *tokens)
{
	t_stopword	*found;
	size_t		read;
	size_t		kept;

	kept = 0;
	read = 0;
	while (read < tokens->count)
	{
		HASH_FIND_STR(stopwords, tokens->items[read], found);
		if (found)
			free(tokens->items[read]);
		else
			tokens->items[kept++] = tokens->items[read];
		read++;
	}
	tokens->count = kept;
}

/* Tabloyu boşaltır ve *stopwords'ü NULL yapar. */
void	stopwords_free(t_stopword **stopwords)
{
	t_stopword	*entry;

	while (*stopwords)
	{
		entry = *stopwords;
		HASH_DEL(*stopwords, entry);
		free(entry->text);
		free(entry);
	}
}
