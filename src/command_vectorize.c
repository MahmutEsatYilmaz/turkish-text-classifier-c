#include "class_names.h"
#include "commands.h"
#include "io.h"
#include "loader.h"
#include "preprocess_file.h"
#include "project_paths.h"
#include "split_file.h"
#include "vectorizer.h"
#include "vocab_file.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define DEFAULT_SPLIT_SEED 42
#define DEFAULT_MAX_WORDS 5000
#define DEFAULT_MIN_DOCUMENTS 2
#define TOP_WORD_COUNT 10
#define OPTIONS "lskacn:m:b:"

/* Ön işleme seçeneklerine ek olarak -n (sözlük boyu) ve -m (kelimenin */
/* geçmesi gereken en az belge), -b (bölünmenin seed'i). Geçersizse 0. */
static int	parse_options(int ac, char **av, t_vectorizer_options *options,
		size_t *split_seed)
{
	int	option;
	int	ok;

	memset(options, 0, sizeof(*options));
	options->max_words = DEFAULT_MAX_WORDS;
	options->min_documents = DEFAULT_MIN_DOCUMENTS;
	*split_seed = DEFAULT_SPLIT_SEED;
	ok = 1;
	option = getopt(ac, av, OPTIONS);
	while (ok && option != -1)
	{
		if (option == 'n')
			ok = io_parse_size(optarg, &options->max_words)
				&& options->max_words > 0;
		else if (option == 'm')
			ok = io_parse_size(optarg, &options->min_documents);
		else if (option == 'b')
			ok = io_parse_size(optarg, split_seed);
		else
			ok = preprocess_options_set(&options->preprocess, option);
		option = getopt(ac, av, OPTIONS);
	}
	return (ok && optind == ac - 1);
}

/* Sözlüğün boyunu ve en sık kelimelerini yazdırır. */
static void	print_vocab(const t_vocab *vocab)
{
	const t_vocab_entry	*entry;
	int					i;

	printf("Eğitimdeki farklı kelime: %zu, sözlük: %zu\n",
		vocab->distinct_count, vocab->count);
	printf("En sık kelimeler:");
	entry = vocab->entries;
	i = 0;
	while (entry && i++ < TOP_WORD_COUNT)
	{
		printf(" %s(%zu)", entry->word, entry->total);
		entry = entry->hh.next;
	}
	printf("\n");
}

/* Vektör başına ortalama dolu değer ve tamamen boş vektör sayısı. */
static void	print_features(const char *name, const t_features *features)
{
	size_t	i;
	size_t	total;
	size_t	empty;

	if (features->count == 0)
		return ;
	total = 0;
	empty = 0;
	i = 0;
	while (i < features->count)
	{
		total += features->rows[i].count;
		empty += (features->rows[i].count == 0);
		i++;
	}
	printf("%-6s %5zu belge, ortalama %.1f farklı kelime, boş vektör %zu\n",
		name, features->count, (double)total / features->count, empty);
}

/* Kelime sayılarını kaydeder: Naive Bayes onları doğrudan kullanır, TF-IDF */
/* ise sözlükle birlikte onlardan hesaplanır. */
static int	save_parts(t_vectorizer *vectorizer, const t_dataset *dataset,
		const t_split *split)
{
	static const char *const	names[PART_COUNT] = {"train", "val", "test"};
	static const char *const	paths[PART_COUNT] = {TRAIN_COUNTS_PATH,
		VALIDATION_COUNTS_PATH, TEST_COUNTS_PATH};
	t_features					features;
	int							part;
	int							ok;

	ok = 1;
	part = 0;
	while (ok && part < PART_COUNT)
	{
		ok = vectorizer_count(vectorizer, dataset, &split->parts[part],
				&features);
		if (ok)
		{
			print_features(names[part], &features);
			ok = features_save(&features, paths[part]);
			features_free(&features);
		}
		part++;
	}
	return (ok);
}

/* Sözlük yalnızca PART_TRAIN belgelerinden öğrenilir. */
static int	vectorize(const t_vectorizer_options *options,
		const t_dataset *dataset, const t_split *split)
{
	t_vectorizer	vectorizer;
	int				ok;

	if (!vectorizer_init(&vectorizer, options))
		return (0);
	ok = vectorizer_fit(&vectorizer, dataset, &split->parts[PART_TRAIN])
		&& io_make_directory(MODELS_DIRECTORY)
		&& vocab_save(&vectorizer.vocab, VOCAB_PATH)
		&& preprocess_options_save(&options->preprocess, PREPROCESS_PATH)
		&& class_names_save(dataset->class_names, dataset->class_count,
			CLASSES_PATH);
	if (ok)
	{
		print_vocab(&vectorizer.vocab);
		ok = save_parts(&vectorizer, dataset, split);
	}
	vectorizer_free(&vectorizer);
	return (ok);
}

/* vectorize: sözlüğü öğrenir, üç parçayı vektörlere çevirip kaydeder. */
int	command_vectorize(int ac, char **av)
{
	t_vectorizer_options	options;
	t_dataset				dataset;
	t_split					split;
	size_t					split_seed;
	int						ok;

	if (!parse_options(ac, av, &options, &split_seed))
		return (EXIT_USAGE);
	if (!load_dataset(&dataset, av[optind]))
		return (1);
	ok = split_load(&split, SPLITS_DIRECTORY, split_seed, dataset.count);
	if (ok)
	{
		ok = vectorize(&options, &dataset, &split);
		split_free(&split);
	}
	dataset_free(&dataset);
	return (!ok);
}
