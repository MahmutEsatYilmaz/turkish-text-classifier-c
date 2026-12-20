#include "class_names.h"
#include "commands.h"
#include "evaluation.h"
#include "mlp_file.h"
#include "naive_bayes.h"
#include "project_paths.h"
#include "tfidf.h"
#include "vocab_file.h"
#include <stdio.h>
#include <string.h>

/* Test vektörlerini yükler; use_tfidf ise TF-IDF'ye çevirir. */
static int	load_test(t_features *test, int use_tfidf)
{
	t_vocab	vocab;

	if (!features_load(test, TEST_COUNTS_PATH))
		return (0);
	if (!use_tfidf)
		return (1);
	if (!vocab_load(&vocab, VOCAB_PATH))
	{
		features_free(test);
		return (0);
	}
	tfidf_apply_all(&vocab, test->rows, test->count);
	vocab_free(&vocab);
	return (1);
}

/* Sonuçları yazdırır ve her belgenin tahminini kaydeder. */
static int	measure(const t_evaluation *evaluation, t_predict predict,
		const void *model)
{
	return (evaluation_report(evaluation, predict, model)
		&& evaluation_save_predictions(evaluation, predict, model));
}

/* Modelin boyları test vektörleriyle tutmuyorsa ölçüm reddedilir. */
static int	test_naive_bayes(const t_evaluation *evaluation, const char *path)
{
	t_naive_bayes	model;
	int				ok;

	if (!naive_bayes_load(&model, path))
		return (0);
	ok = (model.dimension == evaluation->features->dimension
			&& model.class_count == evaluation->class_count);
	if (ok)
		ok = measure(evaluation, naive_bayes_predict, &model);
	else
		fprintf(stderr, "%s: model test verisiyle uyuşmuyor\n", path);
	naive_bayes_free(&model);
	return (ok);
}

/* Sinir ağı için aynı kontrol ve ölçüm. */
static int	test_mlp(const t_evaluation *evaluation, const char *path)
{
	t_mlp	model;
	int		ok;

	if (!mlp_load(&model, path))
		return (0);
	ok = (model.layers[0].input_count == evaluation->features->dimension
			&& model.layers[model.layer_count - 1].output_count
			== (size_t)evaluation->class_count);
	if (ok)
		ok = measure(evaluation, mlp_predict, &model);
	else
		fprintf(stderr, "%s: model test verisiyle uyuşmuyor\n", path);
	mlp_free(&model);
	return (ok);
}

/* test <nb|nb-tfidf|mlp> <model> <ad>: kayıtlı modeli test verisinde ölçer. */
int	command_test(int ac, char **av)
{
	t_evaluation	evaluation;
	t_features		test;
	int				ok;

	if (ac != 4 || (strcmp(av[1], "nb") != 0 && strcmp(av[1], "nb-tfidf") != 0
			&& strcmp(av[1], "mlp") != 0))
		return (EXIT_USAGE);
	evaluation.class_names = class_names_load(CLASSES_PATH,
			&evaluation.class_count);
	if (!evaluation.class_names)
		return (1);
	ok = load_test(&test, strcmp(av[1], "nb") != 0);
	if (ok)
	{
		evaluation.name = av[3];
		evaluation.title = "test verisi";
		evaluation.features = &test;
		if (strcmp(av[1], "mlp") == 0)
			ok = test_mlp(&evaluation, av[2]);
		else
			ok = test_naive_bayes(&evaluation, av[2]);
		features_free(&test);
	}
	class_names_free(evaluation.class_names, evaluation.class_count);
	return (!ok);
}
