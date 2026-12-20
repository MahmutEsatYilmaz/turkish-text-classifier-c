#include "shingles.h"
#include <stdlib.h>

#define WORDS_PER_SHINGLE 5
#define FNV_OFFSET 0xCBF29CE484222325
#define FNV_PRIME 0x100000001B3

/* Kelimelerin FNV-1a özeti; kelime sonundaki '\0' da katılır ki "ab c" ile */
/* "a bc" farklı olsun. */
static uint64_t	hash_words(char **words, size_t count)
{
	uint64_t	hash;
	size_t		i;
	size_t		j;

	hash = FNV_OFFSET;
	i = 0;
	while (i < count)
	{
		j = 0;
		while (words[i][j])
			hash = (hash ^ (unsigned char)words[i][j++]) * FNV_PRIME;
		hash *= FNV_PRIME;
		i++;
	}
	return (hash);
}

/* qsort için küçükten büyüğe sıra. */
static int	compare_hashes(const void *left, const void *right)
{
	uint64_t	a;
	uint64_t	b;

	a = *(const uint64_t *)left;
	b = *(const uint64_t *)right;
	return ((a > b) - (a < b));
}

/* Sıralı dizideki tekrarları siler, kalan sayıyı döndürür. */
static size_t	remove_repeated(uint64_t *hashes, size_t count)
{
	size_t	read;
	size_t	kept;

	kept = 0;
	read = 0;
	while (read < count)
	{
		if (kept == 0 || hashes[kept - 1] != hashes[read])
			hashes[kept++] = hashes[read];
		read++;
	}
	return (kept);
}

/* Beş kelimeden kısa metin tek parça sayılır. Bellek yetmezse 0 döner. */
int	shingles_create(t_shingles *shingles, const t_tokens *tokens)
{
	size_t	length;
	size_t	i;

	shingles->hashes = NULL;
	shingles->count = 0;
	if (tokens->count == 0)
		return (1);
	length = WORDS_PER_SHINGLE;
	if (tokens->count < length)
		length = tokens->count;
	shingles->count = tokens->count - length + 1;
	shingles->hashes = malloc(shingles->count * sizeof(*shingles->hashes));
	if (!shingles->hashes)
		return (0);
	i = 0;
	while (i < shingles->count)
	{
		shingles->hashes[i] = hash_words(tokens->items + i, length);
		i++;
	}
	qsort(shingles->hashes, shingles->count, sizeof(*shingles->hashes),
		compare_hashes);
	shingles->count = remove_repeated(shingles->hashes, shingles->count);
	return (1);
}

/* Jaccard benzerliği: ortak parça / toplam farklı parça (0 ile 1 arası). */
double	shingles_similarity(const t_shingles *a, const t_shingles *b)
{
	size_t	i;
	size_t	j;
	size_t	common;

	if (a->count == 0 || b->count == 0)
		return (0);
	common = 0;
	i = 0;
	j = 0;
	while (i < a->count && j < b->count)
	{
		common += (a->hashes[i] == b->hashes[j]);
		if (a->hashes[i] < b->hashes[j])
			i++;
		else if (a->hashes[i] > b->hashes[j])
			j++;
		else
		{
			i++;
			j++;
		}
	}
	return ((double)common / (a->count + b->count - common));
}

/* Hash listesini serbest bırakır. */
void	shingles_free(t_shingles *shingles)
{
	free(shingles->hashes);
	shingles->hashes = NULL;
	shingles->count = 0;
}
