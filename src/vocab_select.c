#include "vocab_select.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Çok geçen önce gelir. Eşitlikte alfabetik sıra, sonucun her çalıştırmada */
/* aynı olmasını sağlar. */
static int	compare_entries(const t_vocab_entry *a, const t_vocab_entry *b)
{
	if (a->total != b->total)
		return ((a->total < b->total) - (a->total > b->total));
	return (strcmp(a->word, b->word));
}

/* Kelimeyi sözlükten çıkarır ve belleğini bırakır. */
static void	remove_entry(t_vocab *vocab, t_vocab_entry *entry)
{
	HASH_DEL(vocab->entries, entry);
	free(entry->word);
	free(entry);
}

/* min_documents'tan az belgede geçenleri atar, kalanların en sık max_words */
/* tanesini tutar, numaralar ve IDF'yi hesaplar. Bellek yetmezse 0 döner. */
int	vocab_select(t_vocab *vocab, size_t max_words, size_t min_documents)
{
	t_vocab_entry	*entry;
	t_vocab_entry	*next;
	size_t			kept;

	vocab->distinct_count = vocab->count;
	HASH_SORT(vocab->entries, compare_entries);
	kept = 0;
	entry = vocab->entries;
	while (entry)
	{
		next = entry->hh.next;
		if (kept < max_words && entry->document_count >= min_documents)
			entry->index = (int)kept++;
		else
			remove_entry(vocab, entry);
		entry = next;
	}
	vocab->count = kept;
	return (vocab_compute_idf(vocab));
}

/* idf = ln((1 + N) / (1 + df)) + 1. Az belgede geçen kelime büyük değer */
/* alır. Bellek yetmezse 0 döner. */
int	vocab_compute_idf(t_vocab *vocab)
{
	t_vocab_entry	*entry;

	free(vocab->idf);
	vocab->idf = malloc((vocab->count + 1) * sizeof(*vocab->idf));
	if (!vocab->idf)
		return (0);
	entry = vocab->entries;
	while (entry)
	{
		vocab->idf[entry->index] = log((1.0 + vocab->document_count)
				/ (1.0 + entry->document_count)) + 1;
		entry = entry->hh.next;
	}
	return (1);
}
