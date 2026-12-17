#include "commands.h"
#include "dataset.h"
#include "io.h"
#include "loader.h"
#include "preprocess.h"
#include "stats.h"
#include "text.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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

/* -l: küçük harf, -s: durak sözcük çıkar, -k: kök bul. */
static int	parse_options(int ac, char **av, t_preprocess_options *options)
{
	int	option;

	memset(options, 0, sizeof(*options));
	option = getopt(ac, av, "lsk");
	while (option != -1)
	{
		if (option == 'l')
			options->lowercase = 1;
		else if (option == 's')
			options->remove_stopwords = 1;
		else if (option == 'k')
			options->stem = 1;
		else
			return (0);
		option = getopt(ac, av, "lsk");
	}
	return (1);
}

/* Dosyayı okur; içeriği geçerli UTF-8 değilse NULL döner. */
static char	*read_text(const char *path)
{
	char	*text;
	size_t	size;

	text = io_read_file(path, &size);
	if (!text)
		return (NULL);
	if (!text_is_valid_utf8(text, size))
	{
		fprintf(stderr, "%s: bozuk UTF-8\n", path);
		free(text);
		return (NULL);
	}
	text_strip_bom(text);
	return (text);
}

static int	print_tokens(t_preprocessor *preprocessor, const char *text)
{
	t_tokens	tokens;
	size_t		i;

	if (!preprocessor_run(preprocessor, text, &tokens))
		return (0);
	i = 0;
	while (i < tokens.count)
		printf("%s ", tokens.items[i++]);
	printf("\n");
	tokens_free(&tokens);
	return (1);
}

int	command_preprocess(int ac, char **av)
{
	t_preprocess_options	options;
	t_preprocessor			preprocessor;
	char					*text;
	int						ok;

	if (!parse_options(ac, av, &options) || optind != ac - 1)
		return (EXIT_USAGE);
	text = read_text(av[optind]);
	if (!text)
		return (1);
	ok = preprocessor_init(&preprocessor, &options);
	if (ok)
	{
		ok = print_tokens(&preprocessor, text);
		preprocessor_free(&preprocessor);
	}
	free(text);
	return (!ok);
}
