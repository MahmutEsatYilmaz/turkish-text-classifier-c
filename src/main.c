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
		"     kopyaları çıkarır, eğitim/doğrulama/test dosyalarını yazar\n"
		"  %s vectorize [-l] [-s] [-k] [-n sözlük] [-m belge] <veri_klasörü>\n"
		"     -n en sık kaç kelime (5000), -m en az kaç belgede geçmeli (2)\n"
		"  %s nb [-t] [-a alpha]\n"
		"     Naive Bayes: -t TF-IDF ile, -a yumuşatma (1)\n",
		program, program, program, program, program);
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
	else if (ac > 1 && strcmp(av[1], "vectorize") == 0)
		status = command_vectorize(ac - 1, av + 1);
	else if (ac > 1 && strcmp(av[1], "nb") == 0)
		status = command_naive_bayes(ac - 1, av + 1);
	if (status == EXIT_USAGE)
		print_usage(av[0]);
	return (status);
}
