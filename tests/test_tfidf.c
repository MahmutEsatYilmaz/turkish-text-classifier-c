#include "feature_set.h"
#include "vectorizer.h"
#include "vocab_file.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define VOCAB_FILE "build/tests/vocab.bin"
#define FEATURES_FILE "build/tests/features.bin"

/* Beklenen değerler report/tfidf_aciklama.md'de elle hesaplanan örnektir. */
/* Son belge eğitimde yoktur. */
static void	create_dataset(t_dataset *dataset)
{
	static const char *const	texts[] = {"maç gol maç", "maç takım",
		"borsa takım", "maç hava maç", "hava"};
	size_t						i;

	dataset_init(dataset);
	dataset_add_class(dataset, "spor");
	i = 0;
	while (i < sizeof(texts) / sizeof(texts[0]))
		assert(dataset_add_document(dataset, strdup(texts[i++]), 0));
}

/* Kelimenin satırdaki değeri beklenenle (dört basamak) aynı olmalıdır. */
static void	check(const t_vectorizer *vectorizer, const t_sparse *row,
		const char *word, double expected)
{
	const t_vocab_entry	*entry;
	double				actual;
	size_t				i;

	entry = vocab_find(&vectorizer->vocab, word);
	assert(entry);
	actual = 0;
	i = 0;
	while (i < row->count)
	{
		if (row->indices[i] == entry->index)
			actual = row->values[i];
		i++;
	}
	assert(fabs(actual - expected) < 0.0001);
}

static void	check_tfidf(const t_vectorizer *vectorizer,
		const t_sparse *rows)
{
	check(vectorizer, &rows[0], "maç", 0.8356);
	check(vectorizer, &rows[0], "gol", 0.5494);
	check(vectorizer, &rows[0], "borsa", 0);
	check(vectorizer, &rows[1], "maç", 0.7071);
	check(vectorizer, &rows[1], "takım", 0.7071);
	check(vectorizer, &rows[2], "borsa", 0.7960);
	check(vectorizer, &rows[2], "takım", 0.6053);
	check(vectorizer, &rows[3], "maç", 1);
	assert(rows[3].count == 1);
	assert(rows[4].count == 0);
}

/* Kaydedilip yüklenen sözlük ve vektörler birebir aynı olmalıdır. */
static void	check_files(const t_vocab *vocab, const t_features *features)
{
	t_vocab		loaded_vocab;
	t_features	loaded;
	size_t		i;

	assert(vocab_save(vocab, VOCAB_FILE));
	assert(vocab_load(&loaded_vocab, VOCAB_FILE));
	assert(loaded_vocab.count == vocab->count);
	assert(memcmp(loaded_vocab.idf, vocab->idf,
			vocab->count * sizeof(double)) == 0);
	assert(vocab_find(&loaded_vocab, "gol")->index
		== vocab_find(vocab, "gol")->index);
	assert(features_save(features, FEATURES_FILE));
	assert(features_load(&loaded, FEATURES_FILE));
	assert(loaded.count == features->count);
	assert(loaded.dimension == features->dimension);
	i = 0;
	while (i < loaded.count)
	{
		assert(loaded.rows[i].count == features->rows[i].count);
		assert(memcmp(loaded.rows[i].values, features->rows[i].values,
				loaded.rows[i].count * sizeof(float)) == 0);
		i++;
	}
	features_free(&loaded);
	vocab_free(&loaded_vocab);
	assert(!vocab_load(&loaded_vocab, FEATURES_FILE));
	assert(!features_load(&loaded, VOCAB_FILE));
}

/* İlk üç belgeden öğrenir, beş belgenin kelimelerini sayar. */
static void	fit_and_count(t_vectorizer *vectorizer, t_features *features)
{
	static size_t	indices[] = {0, 1, 2, 3, 4};
	t_index_list	list;
	t_dataset		dataset;

	create_dataset(&dataset);
	list.items = indices;
	list.count = 3;
	assert(vectorizer_fit(vectorizer, &dataset, &list));
	list.count = 5;
	assert(vectorizer_count(vectorizer, &dataset, &list, features));
	dataset_free(&dataset);
}

int	main(void)
{
	static const t_vectorizer_options	options = {.max_words = 100,
		.min_documents = 1};
	t_vectorizer						vectorizer;
	t_features							features;

	assert(vectorizer_init(&vectorizer, &options));
	fit_and_count(&vectorizer, &features);
	assert(vectorizer.vocab.count == 4);
	assert(!vocab_find(&vectorizer.vocab, "hava"));
	check(&vectorizer, &features.rows[0], "maç", 2);
	vectorizer_apply_tfidf(&vectorizer, &features);
	check_tfidf(&vectorizer, features.rows);
	check_files(&vectorizer.vocab, &features);
	features_free(&features);
	vectorizer_free(&vectorizer);
	printf("test_tfidf: tamam\n");
	return (0);
}
