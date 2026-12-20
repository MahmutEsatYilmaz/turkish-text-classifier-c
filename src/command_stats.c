#include "commands.h"
#include "dataset.h"
#include "loader.h"
#include "stats.h"

/* stats: sınıf başına belge ve kelime sayılarını gösterir. */
int	command_stats(int ac, char **av)
{
	t_dataset	dataset;

	if (ac != 2)
		return (EXIT_USAGE);
	if (!load_dataset(&dataset, av[1]))
		return (1);
	stats_print(&dataset);
	dataset_free(&dataset);
	return (0);
}
