#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <fann.h>

#define SEED 42
#define SAMPLE_COUNT 4
#define MAX_EPOCHS 1000

/* XOR tablosunun dört satırını bellekte oluşturur. */
static struct fann_train_data	*create_xor_data(void)
{
	struct fann_train_data	*data;
	unsigned int			i;

	data = fann_create_train(SAMPLE_COUNT, 2, 1);
	if (!data)
		return (NULL);
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		data->input[i][0] = i & 1;
		data->input[i][1] = i >> 1;
		data->output[i][0] = (i & 1) ^ (i >> 1);
		i++;
	}
	return (data);
}

/* FANN ağırlıkları saatten gelen seed ile başlatır; aynı sonucu almak için */
/* seed verilip ağırlıklar yeniden üretilir. */
static struct fann	*create_network(void)
{
	struct fann	*network;

	network = fann_create_standard(3, 2, 4, 1);
	if (!network)
		return (NULL);
	fann_set_activation_function_hidden(network, FANN_SIGMOID);
	fann_set_activation_function_output(network, FANN_SIGMOID);
	srand(SEED);
	fann_randomize_weights(network, -0.5, 0.5);
	return (network);
}

/* Tahminleri yazdırır, yanlış tahmin sayısını döndürür. */
static int	count_errors(struct fann *network, struct fann_train_data *data)
{
	unsigned int	i;
	int				errors;
	fann_type		output;

	errors = 0;
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		output = fann_run(network, data->input[i])[0];
		printf("%.0f XOR %.0f = %.4f\n", data->input[i][0],
			data->input[i][1], output);
		errors += fabs(output - data->output[i][0]) > 0.1;
		i++;
	}
	return (errors);
}

int	main(void)
{
	struct fann_train_data	*data;
	struct fann				*network;
	int						errors;

	errors = 1;
	data = create_xor_data();
	network = create_network();
	if (data && network)
	{
		fann_train_on_data(network, data, MAX_EPOCHS, 0, 0.0001f);
		errors = count_errors(network, data);
	}
	if (network)
		fann_destroy(network);
	if (data)
		fann_destroy_train(data);
	return (errors != 0);
}
