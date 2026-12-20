#include "tfidf.h"
#include <stdlib.h>

/* qsort için küçükten büyüğe sıra. */
static int	compare_ints(const void *left, const void *right)
{
	int	a;
	int	b;

	a = *(const int *)left;
	b = *(const int *)right;
	return ((a > b) - (a < b));
}

/* Sıralı index listesindeki tekrarları sayıya çevirir: 3 3 7 -> 3:2, 7:1. */
static void	merge_repeated(t_sparse *vector, size_t count)
{
	size_t	i;

	vector->count = 0;
	i = 0;
	while (i < count)
	{
		if (vector->count > 0
			&& vector->indices[vector->count - 1] == vector->indices[i])
			vector->values[vector->count - 1] += 1;
		else
		{
			vector->indices[vector->count] = vector->indices[i];
			vector->values[vector->count] = 1;
			vector->count++;
		}
		i++;
	}
}

/* Belgenin kelime sayılarını (tf) vektöre yazar. Sözlükte olmayan kelime */
/* yok sayılır. Bellek yetmezse 0 döner. */
int	tfidf_count_words(const t_vocab *vocab, const t_tokens *tokens,
		t_sparse *vector)
{
	t_vocab_entry	*entry;
	size_t			found;
	size_t			i;

	if (!sparse_init(vector, tokens->count))
		return (0);
	found = 0;
	i = 0;
	while (i < tokens->count)
	{
		entry = vocab_find(vocab, tokens->items[i++]);
		if (entry)
			vector->indices[found++] = entry->index;
	}
	qsort(vector->indices, found, sizeof(*vector->indices), compare_ints);
	merge_repeated(vector, found);
	return (1);
}

/* Kelime sayılarını TF-IDF'ye çevirir: tf * idf, sonra L2 normalizasyonu. */
void	tfidf_apply(const t_vocab *vocab, t_sparse *vector)
{
	size_t	i;

	i = 0;
	while (i < vector->count)
	{
		vector->values[i] = (float)(vector->values[i]
				* vocab->idf[vector->indices[i]]);
		i++;
	}
	sparse_normalize(vector);
}

/* Bir parçanın bütün belgelerini çevirir. */
void	tfidf_apply_all(const t_vocab *vocab, t_sparse *vectors, size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
		tfidf_apply(vocab, &vectors[i++]);
}
