#include "duplicates.h"
#include "preprocess.h"
#include "shingles.h"
#include <stdlib.h>

/* Parçalarının en az yarısı ortak olan iki belge aynı haber sayılır. */
#define DUPLICATE_THRESHOLD 0.5

/* İlk count belgenin kelime dizilerini ve diziyi serbest bırakır. */
static void	free_all(t_shingles *shingles, size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
		shingles_free(&shingles[i++]);
	free(shingles);
}

/* Bir belgeyi ön işlemeden geçirip beşli kelime dizilerini çıkarır. */
static int	create_one(t_preprocessor *preprocessor, const char *text,
		t_shingles *shingles)
{
	t_tokens	tokens;
	int			ok;

	if (!preprocessor_run(preprocessor, text, &tokens))
		return (0);
	ok = shingles_create(shingles, &tokens);
	tokens_free(&tokens);
	return (ok);
}

/* Her belgenin parçalarını çıkarır. Yazım farkları önemsiz olsun diye */
/* metinler küçük harfe çevrilir. Hata olursa NULL döner. */
static t_shingles	*create_all(const t_dataset *dataset)
{
	static const t_preprocess_options	options = {.lowercase = 1};
	t_preprocessor						preprocessor;
	t_shingles							*shingles;
	size_t								i;

	if (!preprocessor_init(&preprocessor, &options))
		return (NULL);
	shingles = calloc(dataset->count, sizeof(*shingles));
	i = 0;
	while (shingles && i < dataset->count)
	{
		if (!create_one(&preprocessor, dataset->docs[i].text, &shingles[i]))
		{
			free_all(shingles, dataset->count);
			shingles = NULL;
		}
		i++;
	}
	preprocessor_free(&preprocessor);
	return (shingles);
}

/* Benzerlik en çok kısa / uzun oranı kadar olabilir; bu oran eşiğin */
/* altındaysa pahalı karşılaştırma hiç yapılmaz. */
static int	is_duplicate(const t_shingles *a, const t_shingles *b)
{
	if (a->count < DUPLICATE_THRESHOLD * b->count
		|| b->count < DUPLICATE_THRESHOLD * a->count)
		return (0);
	return (shingles_similarity(a, b) >= DUPLICATE_THRESHOLD);
}

/* index'i kendinden önceki belgelerle karşılaştırır. Benzeri varsa çıkarır; */
/* sınıfları farklıysa doğru etiket belirsizdir, ikisini de çıkarır. */
static void	check_document(const t_dataset *dataset,
		const t_shingles *shingles, size_t index, char *excluded)
{
	size_t	i;

	i = 0;
	while (i < index)
	{
		if (is_duplicate(&shingles[i], &shingles[index]))
		{
			excluded[index] = 1;
			if (dataset->docs[i].label != dataset->docs[index].label)
				excluded[i] = 1;
		}
		i++;
	}
}

/* Her belge için 1 (çıkar) veya 0 (kalsın) içeren diziyi döndürür; çağıran */
/* serbest bırakır. Benzer haberlerden yalnızca ilki kalır. */
/* ponytail: O(n^2) karşılaştırma, binlerce belgeye yeter; yüz binlerce */
/* belge gerekirse MinHash'e geçilir. */
char	*duplicates_find(const t_dataset *dataset)
{
	t_shingles	*shingles;
	char		*excluded;
	size_t		i;

	shingles = create_all(dataset);
	if (!shingles)
		return (NULL);
	excluded = calloc(dataset->count, 1);
	i = 0;
	while (excluded && i < dataset->count)
		check_document(dataset, shingles, i++, excluded);
	free_all(shingles, dataset->count);
	return (excluded);
}
