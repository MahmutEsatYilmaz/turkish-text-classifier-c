#include "duplicates.h"
#include "rng.h"
#include "split.h"
#include "split_file.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CLASS_SIZE 100
#define DIRECTORY "build/tests"

static void	add(t_dataset *dataset, const char *text, int label)
{
	char	*copy;

	copy = strdup(text);
	assert(copy && dataset_add_document(dataset, copy, label));
}

/* splitmix64'ün yayımlanmış ilk değeri (seed 0). */
static void	test_rng(void)
{
	t_rng	rng;

	rng_init(&rng, 0);
	assert(rng_next(&rng) == 0xE220A8397B1DCDAF);
}

static void	test_duplicates(void)
{
	t_dataset	dataset;
	char		*excluded;

	dataset_init(&dataset);
	dataset_add_class(&dataset, "a");
	dataset_add_class(&dataset, "b");
	add(&dataset, "bir iki üç dört beş altı yedi sekiz", 0);
	add(&dataset, "BİR, iki üç dört beş altı yedi sekiz!", 0);
	add(&dataset, "bir iki üç dört beş kedi köpek kuş balık", 0);
	add(&dataset, "elma armut kiraz çilek muz kavun", 0);
	add(&dataset, "Elma armut kiraz çilek muz kavun", 1);
	add(&dataset, "", 0);
	add(&dataset, "", 1);
	excluded = duplicates_find(&dataset);
	assert(excluded);
	assert(memcmp(excluded, "\0\1\0\1\1\0\0", 7) == 0);
	free(excluded);
	dataset_free(&dataset);
}

/* Çıkarılan belge hiçbir parçada yoktur, kalanlar tam bir kez geçer. */
static void	check_coverage(const t_split *split, const char *excluded)
{
	char	seen[2 * CLASS_SIZE];
	size_t	i;
	int		part;

	memset(seen, 0, sizeof(seen));
	part = 0;
	while (part < PART_COUNT)
	{
		i = 0;
		while (i < split->parts[part].count)
		{
			seen[split->parts[part].items[i]]++;
			i++;
		}
		part++;
	}
	i = 0;
	while (i < sizeof(seen))
	{
		assert(seen[i] + excluded[i] == 1);
		i++;
	}
}

static void	check_same(const t_split *a, const t_split *b)
{
	int	part;

	part = 0;
	while (part < PART_COUNT)
	{
		assert(a->parts[part].count == b->parts[part].count);
		assert(memcmp(a->parts[part].items, b->parts[part].items,
				a->parts[part].count * sizeof(size_t)) == 0);
		part++;
	}
}

static void	test_split(void)
{
	t_dataset	dataset;
	t_split		first;
	t_split		second;
	char		excluded[2 * CLASS_SIZE];
	size_t		i;

	dataset_init(&dataset);
	dataset_add_class(&dataset, "a");
	dataset_add_class(&dataset, "b");
	i = 0;
	while (i < 2 * CLASS_SIZE)
		add(&dataset, "x", i++ / CLASS_SIZE);
	memset(excluded, 0, sizeof(excluded));
	memset(excluded, 1, 20);
	assert(split_create(&first, &dataset, excluded, 42));
	check_coverage(&first, excluded);
	assert(split_count_class(&first, &dataset, PART_TRAIN, 0) == 56);
	assert(split_count_class(&first, &dataset, PART_VALIDATION, 0) == 12);
	assert(split_count_class(&first, &dataset, PART_TEST, 1) == 15);
	assert(split_save(&first, DIRECTORY, 42, dataset.count));
	assert(!split_load(&second, DIRECTORY, 42, dataset.count + 1));
	assert(split_load(&second, DIRECTORY, 42, dataset.count));
	check_same(&first, &second);
	split_free(&second);
	split_free(&first);
	dataset_free(&dataset);
}

int	main(void)
{
	test_rng();
	test_duplicates();
	test_split();
	printf("test_split: tamam\n");
	return (0);
}
