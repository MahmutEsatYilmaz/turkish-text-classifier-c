#include "mlp_options.h"
#include "io.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_LAYER_SIZE 4096
#define OPTIONS "g:r:b:e:p:n:s:o:"

/* results/grid.csv aramasında doğrulama kaybı en düşük çıkan ayar. */
static void	set_defaults(t_mlp_options *options)
{
	memset(options, 0, sizeof(*options));
	options->hidden_sizes[0] = 256;
	options->hidden_count = 1;
	options->trainer.rate = 0.1;
	options->trainer.batch_size = 32;
	options->trainer.epoch_count = 300;
	options->trainer.patience = 10;
	options->trainer.seed = 42;
}

/* "128" ya da "128,64": gizli katmanların nöron sayıları. */
static int	parse_hidden(t_mlp_options *options, char *text)
{
	char	*item;
	char	*rest;
	size_t	size;

	options->hidden_count = 0;
	item = strtok_r(text, ",", &rest);
	while (item)
	{
		if (options->hidden_count == MAX_HIDDEN_LAYERS
			|| !io_parse_size(item, &size)
			|| size == 0 || size > MAX_LAYER_SIZE)
			return (0);
		options->hidden_sizes[options->hidden_count++] = size;
		item = strtok_r(NULL, ",", &rest);
	}
	return (options->hidden_count > 0);
}

/* Tek bir seçeneği okur; değeri geçersizse 0 döner. */
static int	parse_option(t_mlp_options *options, int option)
{
	size_t	seed;

	if (option == 'g')
		return (parse_hidden(options, optarg));
	if (option == 'r')
		return (io_parse_positive(optarg, &options->trainer.rate));
	if (option == 'b')
		return (io_parse_size(optarg, &options->trainer.batch_size)
			&& options->trainer.batch_size > 0);
	if (option == 'e')
		return (io_parse_size(optarg, &options->trainer.epoch_count)
			&& options->trainer.epoch_count > 0);
	if (option == 'p')
		return (io_parse_size(optarg, &options->trainer.patience));
	if (option == 'n')
		return (io_parse_size(optarg, &options->train_limit)
			&& options->train_limit > 0);
	if (option != 's' || !io_parse_size(optarg, &seed))
		return (0);
	options->trainer.seed = seed;
	return (1);
}

/* Geçersiz seçenek varsa 0 döner. */
int	mlp_options_parse(t_mlp_options *options, int ac, char **av)
{
	int	option;

	set_defaults(options);
	option = getopt(ac, av, OPTIONS);
	while (option != -1)
	{
		if (option == 'o')
			options->model_path = optarg;
		else if (!parse_option(options, option))
			return (0);
		option = getopt(ac, av, OPTIONS);
	}
	return (optind == ac);
}

/* Örnek: mlp_g128-64_r0.1_b32_e30_s42. Her ayar ada girer ki deneyler */
/* birbirinin sonuç dosyasını ezmesin. */
void	mlp_options_name(const t_mlp_options *options, char *name, size_t size)
{
	size_t	used;
	int		i;

	used = snprintf(name, size, "mlp_g%zu", options->hidden_sizes[0]);
	i = 1;
	while (i < options->hidden_count && used < size)
		used += snprintf(name + used, size - used, "-%zu",
				options->hidden_sizes[i++]);
	if (used < size)
		used += snprintf(name + used, size - used, "_r%g_b%zu_e%zu_s%llu",
				options->trainer.rate, options->trainer.batch_size,
				options->trainer.epoch_count,
				(unsigned long long)options->trainer.seed);
	if (options->trainer.patience > 0 && used < size)
		used += snprintf(name + used, size - used, "_p%zu",
				options->trainer.patience);
	if (options->train_limit > 0 && used < size)
		snprintf(name + used, size - used, "_n%zu", options->train_limit);
}
