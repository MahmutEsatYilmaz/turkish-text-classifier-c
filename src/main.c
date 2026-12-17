#include "commands.h"
#include <stdio.h>
#include <string.h>

static void	print_usage(const char *program)
{
	fprintf(stderr, "Kullanım:\n"
		"  %s stats <veri_klasörü>\n"
		"  %s preprocess [-l] [-s] [-k] <dosya>\n"
		"     -l küçük harf, -s durak sözcükleri çıkar, -k kök bul\n"
		"  %s split [-s seed] <veri_klasörü>\n"
		"     kopyaları çıkarır, eğitim/doğrulama/test dosyalarını yazar\n",
		program, program, program);
}

int	main(int ac, char **av)
{
	int	status;

	status = EXIT_USAGE;
	if (ac > 1 && strcmp(av[1], "stats") == 0)
		status = command_stats(ac - 1, av + 1);
	else if (ac > 1 && strcmp(av[1], "preprocess") == 0)
		status = command_preprocess(ac - 1, av + 1);
	else if (ac > 1 && strcmp(av[1], "split") == 0)
		status = command_split(ac - 1, av + 1);
	if (status == EXIT_USAGE)
		print_usage(av[0]);
	return (status);
}
