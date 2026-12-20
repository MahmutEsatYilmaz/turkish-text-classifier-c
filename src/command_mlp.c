#include "commands.h"
#include "experiment.h"
#include "mlp_options.h"
#include "preprocess_file.h"
#include "project_paths.h"
#include "result_file.h"
#include "text_model_file.h"
#include "timer.h"
#include "vocab_file.h"
#include <string.h>

/* Katman boyları: girdi (sözlük), gizli katmanlar, çıkış (sınıf sayısı). */
static int	create_network(t_mlp *mlp, const t_experiment *experiment,
		const t_mlp_options *options)
{
	size_t	sizes[MAX_HIDDEN_LAYERS + 2];

	sizes[0] = experiment->train.dimension;
	memcpy(sizes + 1, options->hidden_sizes,
		options->hidden_count * sizeof(*sizes));
	sizes[options->hidden_count + 1] = experiment->class_count;
	if (mlp_init(mlp, sizes, options->hidden_count + 1,
			options->trainer.seed))
		return (1);
	fprintf(stderr, "Sinir ağı için bellek yetmedi\n");
	return (0);
}

/* Eğitir ve epoch'ları results/<deney>_log.csv dosyasına yazar. */
static int	train(const t_mlp *mlp, const t_experiment *experiment,
		const t_mlp_options *options)
{
	FILE	*log;
	double	start;
	int		ok;

	log = result_open(experiment->name, "_log.csv");
	if (!log)
		return (0);
	start = timer_now();
	ok = trainer_run(mlp, experiment, &options->trainer, log);
	printf("Eğitim süresi: %.6f sn\n", timer_now() - start);
	return (result_close(log, experiment->name) && ok);
}

/* Ağı, tahminde gereken ön işleme ayarı, sözlük ve sınıf adlarıyla tek */
/* dosyaya yazar. model, ağı ve adları ödünç alır; serbest bırakmaz. */
static int	save_model(const t_mlp *mlp, const t_experiment *experiment,
		const char *path)
{
	t_text_model	model;
	int				ok;

	model.mlp = *mlp;
	model.class_names = experiment->class_names;
	model.class_count = experiment->class_count;
	if (!preprocess_options_load(&model.vectorizer.options.preprocess,
			PREPROCESS_PATH)
		|| !vocab_load(&model.vectorizer.vocab, VOCAB_PATH))
		return (0);
	ok = text_model_save(&model, path);
	vocab_free(&model.vectorizer.vocab);
	return (ok);
}

/* mlp: sinir ağını eğitir, doğrulama verisinde ölçer, istenirse kaydeder. */
int	command_mlp(int ac, char **av)
{
	t_mlp_options	options;
	t_experiment	experiment;
	t_mlp			mlp;
	int				ok;

	if (!mlp_options_parse(&options, ac, av))
		return (EXIT_USAGE);
	if (!experiment_load(&experiment, 1))
		return (1);
	mlp_options_name(&options, experiment.name, sizeof(experiment.name));
	if (options.train_limit > 0)
		features_sample(&experiment.train, options.train_limit,
			options.trainer.seed);
	ok = create_network(&mlp, &experiment, &options);
	if (ok)
	{
		ok = train(&mlp, &experiment, &options);
		printf("\n");
		ok = ok && experiment_report(&experiment, mlp_predict, &mlp);
		if (ok && options.model_path)
			ok = save_model(&mlp, &experiment, options.model_path);
		mlp_free(&mlp);
	}
	experiment_free(&experiment);
	return (!ok);
}
