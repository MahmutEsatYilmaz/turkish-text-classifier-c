#include "vocab.h"
#include <stdlib.h>
#include <string.h>

/* Boş sözlük. */
void	vocab_init(t_vocab *vocab)
{
	memset(vocab, 0, sizeof(*vocab));
}

/* Sözlükte olmayan bir kelimeyi sona ekler; bellek yetmezse NULL döner. */
t_vocab_entry	*vocab_insert(t_vocab *vocab, const char *word)
{
	t_vocab_entry	*entry;

	entry = calloc(1, sizeof(*entry));
	if (!entry)
		return (NULL);
	entry->word = strdup(word);
	if (!entry->word)
	{
		free(entry);
		return (NULL);
	}
	entry->index = (int)vocab->count;
	HASH_ADD_KEYPTR(hh, vocab->entries, entry->word, strlen(entry->word),
		entry);
	vocab->count++;
	return (entry);
}

/* Bir eğitim belgesinin kelimelerini sayar; bellek yetmezse 0 döner. */
int	vocab_add_document(t_vocab *vocab, const t_tokens *tokens)
{
	t_vocab_entry	*entry;
	size_t			i;

	vocab->document_count++;
	i = 0;
	while (i < tokens->count)
	{
		entry = vocab_find(vocab, tokens->items[i]);
		if (!entry)
			entry = vocab_insert(vocab, tokens->items[i]);
		if (!entry)
			return (0);
		entry->total++;
		if (entry->last_document != vocab->document_count)
		{
			entry->last_document = vocab->document_count;
			entry->document_count++;
		}
		i++;
	}
	return (1);
}

/* Kelime sözlükte yoksa NULL döner. */
t_vocab_entry	*vocab_find(const t_vocab *vocab, const char *word)
{
	t_vocab_entry	*entry;

	HASH_FIND_STR(vocab->entries, word, entry);
	return (entry);
}

/* Bütün kelimeleri ve IDF dizisini serbest bırakır. */
void	vocab_free(t_vocab *vocab)
{
	t_vocab_entry	*entry;

	while (vocab->entries)
	{
		entry = vocab->entries;
		HASH_DEL(vocab->entries, entry);
		free(entry->word);
		free(entry);
	}
	free(vocab->idf);
	vocab_init(vocab);
}
