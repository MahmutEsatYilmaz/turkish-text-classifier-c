#include "commands.h"
#include "io.h"
#include "preprocess.h"
#include "text.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Ön işleme harflerini okur; tanınmayan harfte 0 döner. */
static int	parse_options(int ac, char **av, t_preprocess_options *options)
{
	int	option;

	memset(options, 0, sizeof(*options));
	option = getopt(ac, av, "lskac");
	while (option != -1)
	{
		if (!preprocess_options_set(options, option))
			return (0);
		option = getopt(ac, av, "lskac");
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

/* Ön işlemeden geçen kelimeleri tek satırda yazdırır. */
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

/* preprocess: bir dosyanın ön işlemeden sonraki halini gösterir. */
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
