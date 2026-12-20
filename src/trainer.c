#include "trainer.h"
#include "activation.h"
#include <stdlib.h>

/* Bir parçanın ortalama kaybını ve doğruluğunu ekrana ve log'a yazar. */
static void	log_part(const t_mlp *mlp, const t_features *features, FILE *log)
{
	double	loss;
	double	correct;
	size_t	i;

	loss = 0;
	correct = 0;
	i = 0;
	while (i < features->count)
	{
		correct += (mlp_predict(mlp, &features->rows[i])
				== features->labels[i]);
		loss += cross_entropy(mlp_probabilities(mlp), features->labels[i]);
		i++;
	}
	if (features->count > 0)
	{
		loss /= features->count;
		correct /= features->count;
	}
	fprintf(log, ",%.6f,%.6f", loss, correct);
	printf("  %9.4f %9.4f", loss, correct);
}

/* Mini-batch SGD ile bir epoch: belgeler order sırasıyla gezilir, her */
/* batch_size belgede bir ağırlıklar ortalama gradyanla güncellenir. */
static void	train_epoch(const t_mlp *mlp, const t_features *train,
		const size_t *order, const t_trainer_options *options)
{
	size_t	in_batch;
	size_t	i;

	in_batch = 0;
	i = 0;
	while (i < train->count)
	{
		mlp_backward(mlp, &train->rows[order[i]], train->labels[order[i]]);
		in_batch++;
		i++;
		if (in_batch == options->batch_size || i == train->count)
		{
			mlp_step(mlp, options->rate / in_batch);
			in_batch = 0;
		}
	}
}

static size_t	*create_order(size_t count)
{
	size_t	*order;
	size_t	i;

	order = malloc((count + 1) * sizeof(*order));
	i = 0;
	while (order && i < count)
	{
		order[i] = i;
		i++;
	}
	return (order);
}

/* Her epoch'ta belgeleri yeniden karıştırır: sınıf sınıf sıralı gelselerdi */
/* ağ hep son gördüğü sınıfa kayardı. Epoch sonunda iki parçanın da kaybı */
/* ve doğruluğu log'a yazılır. Bellek yetmezse 0 döner. */
int	trainer_run(const t_mlp *mlp, const t_experiment *experiment,
		const t_trainer_options *options, FILE *log)
{
	t_rng	rng;
	size_t	*order;
	size_t	epoch;

	order = create_order(experiment->train.count);
	if (!order)
		return (0);
	rng_init(&rng, options->seed);
	fprintf(log, "epoch,egitim_kaybi,egitim_dogrulugu,"
		"dogrulama_kaybi,dogrulama_dogrulugu\n");
	printf("EPOCH    EĞİTİM: KAYIP, DOĞRULUK  DOĞRULAMA: KAYIP, DOĞRULUK\n");
	epoch = 1;
	while (epoch <= options->epoch_count)
	{
		rng_shuffle(&rng, order, experiment->train.count);
		train_epoch(mlp, &experiment->train, order, options);
		fprintf(log, "%zu", epoch);
		printf("%5zu", epoch++);
		log_part(mlp, &experiment->train, log);
		log_part(mlp, &experiment->validation, log);
		fprintf(log, "\n");
		printf("\n");
	}
	free(order);
	return (1);
}
