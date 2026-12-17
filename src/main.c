#include "dataset.h"
#include "loader.h"
#include "stats.h"
#include <stdio.h>
#include <string.h>

static int	print_usage(const char *program)
{
	fprintf(stderr, "Kullanım: %s stats <veri_klasörü>\n", program);
	return (2);
}

static int	run_stats(const char *root)
{
	t_dataset	dataset;

	if (!load_dataset(&dataset, root))
		return (1);
	stats_print(&dataset);
	dataset_free(&dataset);
	return (0);
}

int	main(int ac, char **av)
{
	if (ac == 3 && strcmp(av[1], "stats") == 0)
		return (run_stats(av[2]));
	return (print_usage(av[0]));
}
