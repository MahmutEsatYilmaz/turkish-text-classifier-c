#include "commands.h"
#include "experiment.h"
#include "io.h"
#include "naive_bayes.h"
#include "project_paths.h"
#include "timer.h"
#include <stdio.h>
#include <unistd.h>

#define DEFAULT_ALPHA 1.0
#define PATH_SIZE 4096

/* -t: kelime sayıları yerine TF-IDF, -a: Laplace yumuşatma katsayısı. */
static int	parse_options(int ac, char **av, int *use_tfidf, double *alpha)
{
	int	option;
	int	ok;

	*use_tfidf = 0;
	*alpha = DEFAULT_ALPHA;
	ok = 1;
	option = getopt(ac, av, "ta:");
	while (ok && option != -1)
	{
		if (option == 't')
			*use_tfidf = 1;
		else
			ok = (option == 'a' && io_parse_positive(optarg, alpha));
		option = getopt(ac, av, "ta:");
	}
	return (ok && optind == ac);
}

/* Örnek: nb_counts, alpha 1 değilse nb_tfidf_a0.1 */
static void	set_name(t_experiment *experiment, int use_tfidf, double alpha)
{
	const char	*input;

	input = "counts";
	if (use_tfidf)
		input = "tfidf";
	if (alpha == DEFAULT_ALPHA)
		snprintf(experiment->name, EXPERIMENT_NAME_SIZE, "nb_%s", input);
	else
		snprintf(experiment->name, EXPERIMENT_NAME_SIZE, "nb_%s_a%g", input,
			alpha);
}

/* Modeli eğitir, süresini yazdırır ve doğrulama verisinde ölçer. */
static int	train_and_report(t_experiment *experiment, double alpha)
{
	t_naive_bayes	model;
	double			start;
	char			path[PATH_SIZE];
	int				ok;

	start = timer_now();
	if (!naive_bayes_train(&model, &experiment->train,
			experiment->class_count, alpha))
		return (0);
	printf("Eğitim süresi: %.6f sn\n", timer_now() - start);
	snprintf(path, sizeof(path), "%s/%s.bin", MODELS_DIRECTORY,
		experiment->name);
	ok = experiment_report(experiment, naive_bayes_predict, &model)
		&& naive_bayes_save(&model, path);
	naive_bayes_free(&model);
	return (ok);
}

/* nb: Naive Bayes'i kelime sayıları veya TF-IDF ile eğitir ve ölçer. */
int	command_naive_bayes(int ac, char **av)
{
	t_experiment	experiment;
	double			alpha;
	int				use_tfidf;
	int				ok;

	if (!parse_options(ac, av, &use_tfidf, &alpha))
		return (EXIT_USAGE);
	if (!experiment_load(&experiment, use_tfidf))
		return (1);
	set_name(&experiment, use_tfidf, alpha);
	experiment_print_baselines(&experiment);
	ok = train_and_report(&experiment, alpha);
	experiment_free(&experiment);
	return (!ok);
}
