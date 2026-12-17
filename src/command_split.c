#include "commands.h"
#include "duplicates.h"
#include "loader.h"
#include "split.h"
#include "split_file.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define SPLITS_DIRECTORY "data/splits"
#define DEFAULT_SEED 42

/* Yalnızca "-s <sayı>" seçeneğini kabul eder; geçersizse 0 döner. */
static int	parse_seed(int ac, char **av, uint64_t *seed)
{
	char	*end;
	int		option;

	*seed = DEFAULT_SEED;
	option = getopt(ac, av, "s:");
	while (option != -1)
	{
		if (option != 's' || optarg[0] < '0' || optarg[0] > '9')
			return (0);
		errno = 0;
		*seed = strtoull(optarg, &end, 10);
		if (*end != '\0' || errno != 0)
			return (0);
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

static int	save_split(const t_split *split, const t_dataset *dataset,
		uint64_t seed)
{
	if (mkdir(SPLITS_DIRECTORY, 0755) != 0 && errno != EEXIST)
	{
		perror(SPLITS_DIRECTORY);
		return (0);
	}
	if (!split_save(split, SPLITS_DIRECTORY, seed, dataset->count))
		return (0);
	print_split(split, dataset);
	return (1);
}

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
