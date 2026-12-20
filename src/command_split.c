#include "commands.h"
#include "duplicates.h"
#include "io.h"
#include "loader.h"
#include "project_paths.h"
#include "split.h"
#include "split_file.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define DEFAULT_SEED 42

/* Yalnızca "-s <sayı>" seçeneğini kabul eder; geçersizse 0 döner. */
static int	parse_seed(int ac, char **av, uint64_t *seed)
{
	size_t	value;
	int		option;

	*seed = DEFAULT_SEED;
	option = getopt(ac, av, "s:");
	while (option != -1)
	{
		if (option != 's' || !io_parse_size(optarg, &value))
			return (0);
		*seed = value;
		option = getopt(ac, av, "s:");
	}
	return (1);
}

/* Sınıf başına parça boylarını yazdırır. */
static void	print_split(const t_split *split, const t_dataset *dataset)
{
	const t_index_list	*parts;
	int					label;

	printf("SINIF             EGITIM  DOGRULAMA     TEST\n");
	label = 0;
	while (label < dataset->class_count)
	{
		printf("%-16s %7zu %10zu %8zu\n", dataset->class_names[label],
			split_count_class(split, dataset, PART_TRAIN, label),
			split_count_class(split, dataset, PART_VALIDATION, label),
			split_count_class(split, dataset, PART_TEST, label));
		label++;
	}
	parts = split->parts;
	printf("%-16s %7zu %10zu %8zu\n", "TOPLAM", parts[PART_TRAIN].count,
		parts[PART_VALIDATION].count, parts[PART_TEST].count);
	printf("Çıkarılan kopya: %zu\n", dataset->count - parts[PART_TRAIN].count
		- parts[PART_VALIDATION].count - parts[PART_TEST].count);
}

/* Üç parçayı data/splits'e yazar. */
static int	save_split(const t_split *split, const t_dataset *dataset,
		uint64_t seed)
{
	if (!io_make_directory(SPLITS_DIRECTORY)
		|| !split_save(split, SPLITS_DIRECTORY, seed, dataset->count))
		return (0);
	print_split(split, dataset);
	return (1);
}

/* Kopyaları çıkarır, kalan belgeleri böler ve sonucu kaydeder. */
static int	split_dataset(const t_dataset *dataset, uint64_t seed)
{
	t_split	split;
	char	*excluded;
	int		ok;

	excluded = duplicates_find(dataset);
	if (!excluded)
		return (0);
	ok = split_create(&split, dataset, excluded, seed);
	free(excluded);
	if (!ok)
		return (0);
	ok = save_split(&split, dataset, seed);
	split_free(&split);
	return (ok);
}

/* split: veriyi eğitim, doğrulama ve test parçalarına ayırır. */
int	command_split(int ac, char **av)
{
	t_dataset	dataset;
	uint64_t	seed;
	int			ok;

	if (!parse_seed(ac, av, &seed) || optind != ac - 1)
		return (EXIT_USAGE);
	if (!load_dataset(&dataset, av[optind]))
		return (1);
	ok = split_dataset(&dataset, seed);
	dataset_free(&dataset);
	return (!ok);
}
