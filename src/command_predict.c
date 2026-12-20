#include "commands.h"
#include "project_paths.h"
#include "text.h"
#include "text_model_file.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/* Model dosyasını belirler; tek bir metin verilmemişse 0 döner. */
static int	parse_options(int ac, char **av, const char **model_path)
{
	int	option;

	*model_path = MODEL_PATH;
	option = getopt(ac, av, "m:");
	while (option != -1)
	{
		if (option != 'm')
			return (0);
		*model_path = optarg;
		option = getopt(ac, av, "m:");
	}
	return (optind == ac - 1);
}

/* En olası sınıfı, ardından bütün sınıfların olasılıklarını yazdırır. */
static void	print_prediction(const t_text_model *model,
		const double *probabilities, size_t known_words)
{
	int	best;
	int	i;

	best = 0;
	i = 1;
	while (i < model->class_count)
	{
		if (probabilities[i] > probabilities[best])
			best = i;
		i++;
	}
	printf("Tahmin: %s\n\n", model->class_names[best]);
	i = 0;
	while (i < model->class_count)
	{
		printf("  %-12s %%%.1f\n", model->class_names[i],
			100 * probabilities[i]);
		i++;
	}
	printf("\nSözlükte bulunan farklı kelime: %zu\n", known_words);
}

/* Sözlükten hiç kelime yoksa ağın elinde bilgi yoktur; tahmin verilmez. */
static int	predict(t_text_model *model, const char *text)
{
	const double	*probabilities;
	size_t			known_words;

	probabilities = text_model_classify(model, text, &known_words);
	if (!probabilities)
	{
		fprintf(stderr, "Tahmin için bellek yetmedi\n");
		return (0);
	}
	if (known_words == 0)
	{
		fprintf(stderr, "Metindeki hiçbir kelime sözlükte yok, "
			"tahmin yapılamadı\n");
		return (0);
	}
	print_prediction(model, probabilities, known_words);
	return (1);
}

/* predict [-m model] <metin>: metnin sınıfını söyler. */
int	command_predict(int ac, char **av)
{
	t_text_model	model;
	const char		*path;
	int				ok;

	if (!parse_options(ac, av, &path))
		return (EXIT_USAGE);
	if (!text_is_valid_utf8(av[optind], strlen(av[optind])))
	{
		fprintf(stderr, "Metin geçerli UTF-8 değil\n");
		return (1);
	}
	if (!text_model_load(&model, path))
		return (1);
	ok = predict(&model, av[optind]);
	text_model_free(&model);
	return (!ok);
}
