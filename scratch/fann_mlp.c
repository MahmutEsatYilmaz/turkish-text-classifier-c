/* FANN gerçek veriyle yeterli mi? Epoch süresini ve doğrulama sonucunu ölçer. */
/* Proje klasöründe, "make" ve "tsinif vectorize" sonrasında: */
/* gcc -std=c11 -D_POSIX_C_SOURCE=200809L -O2 -Iinclude scratch/fann_mlp.c */
/*   $(ls build/release/[!m]*.o build/release/metrics.o) */
/*   third_party/libstemmer_c/libstemmer.a -lfann -licuuc -lm */
/*   -o scratch/bin/fann_mlp && scratch/bin/fann_mlp */
#include "experiment.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <fann.h>

#define SEED 42
#define HIDDEN 128
#define EPOCHS 10
#define RATE 0.1f

/* Seyrek satırları FANN'ın istediği yoğun dizilere açar. */
static struct fann_train_data	*to_dense(const t_features *features,
		int class_count)
{
	struct fann_train_data	*data;
	const t_sparse			*row;
	size_t					i;
	size_t					j;

	data = fann_create_train(features->count, features->dimension,
			class_count);
	i = 0;
	while (data && i < features->count)
	{
		row = &features->rows[i];
		j = 0;
		while (j < features->dimension)
			data->input[i][j++] = 0;
		j = 0;
		while (j < (size_t)class_count)
			data->output[i][j++] = 0;
		j = 0;
		while (j < row->count)
		{
			data->input[i][row->indices[j]] = row->values[j];
			j++;
		}
		data->output[i][features->labels[i]] = 1;
		i++;
	}
	return (data);
}

static struct fann	*create_network(const t_experiment *experiment)
{
	struct fann	*network;

	network = fann_create_standard(3, experiment->train.dimension, HIDDEN,
			experiment->class_count);
	if (!network)
		return (NULL);
	fann_set_activation_function_hidden(network, FANN_SIGMOID);
	fann_set_activation_function_output(network, FANN_SIGMOID);
	fann_set_training_algorithm(network, FANN_TRAIN_INCREMENTAL);
	fann_set_learning_rate(network, RATE);
	srand(SEED);
	fann_randomize_weights(network, -0.1, 0.1);
	return (network);
}

/* En büyük çıkışı tahmin sayar, doğru tahmin oranını döndürür. */
static double	measure(struct fann *network, struct fann_train_data *data)
{
	fann_type		*output;
	unsigned int	i;
	unsigned int	label;
	unsigned int	best;
	double			correct;

	correct = 0;
	i = 0;
	while (i < data->num_data)
	{
		output = fann_run(network, data->input[i]);
		best = 0;
		label = 0;
		while (++label < data->num_output)
		{
			if (output[label] > output[best])
				best = label;
		}
		correct += data->output[i++][best];
	}
	return (correct / data->num_data);
}

static void	train(struct fann *network, struct fann_train_data *data,
		struct fann_train_data *validation)
{
	struct timespec	start;
	struct timespec	end;
	float			mse;
	int				epoch;

	epoch = 0;
	while (++epoch <= EPOCHS)
	{
		clock_gettime(CLOCK_MONOTONIC, &start);
		fann_shuffle_train_data(data);
		mse = fann_train_epoch(network, data);
		clock_gettime(CLOCK_MONOTONIC, &end);
		printf("epoch %2d: MSE %.5f, doğrulama %.4f, %.2f sn\n", epoch, mse,
			measure(network, validation), (end.tv_sec - start.tv_sec)
			+ (end.tv_nsec - start.tv_nsec) / 1e9);
		fflush(stdout);
	}
}

int	main(void)
{
	t_experiment			experiment;
	struct fann_train_data	*data;
	struct fann_train_data	*validation;
	struct fann				*network;

	if (!experiment_load(&experiment, 1))
		return (1);
	data = to_dense(&experiment.train, experiment.class_count);
	validation = to_dense(&experiment.validation, experiment.class_count);
	network = create_network(&experiment);
	if (!data || !validation || !network)
		return (1);
	train(network, data, validation);
	fann_destroy(network);
	fann_destroy_train(data);
	fann_destroy_train(validation);
	experiment_free(&experiment);
	return (0);
}
