#include "naive_bayes.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

#define MODEL_FILE "build/tests/naive_bayes.bin"

/* row'u dense bir diziden oluşturur (sıfırlar atlanır). */
static void	make_row(t_sparse *row, const float *values, size_t dimension)
{
	size_t	i;

	assert(sparse_init(row, dimension));
	i = 0;
	while (i < dimension)
	{
		if (values[i] != 0)
		{
			row->indices[row->count] = (int)i;
			row->values[row->count++] = values[i];
		}
		i++;
	}
}

/* Elle hesaplanan örnek (V = 3, alpha = 1): */
/* a sınıfı: [2 1 0] ve [1 0 0] -> toplam [3 1 0], 4 kelime */
/*           P(t | a) = (3+1)/7, (1+1)/7, (0+1)/7, P(a) = 2/3 */
/* b sınıfı: [0 1 2]            -> P(t | b) = 1/6, 2/6, 3/6, P(b) = 1/3 */
static void	train_example(t_naive_bayes *model, t_features *train)
{
	static const float	documents[3][3] = {{2, 1, 0}, {1, 0, 0}, {0, 1, 2}};
	static const int	labels[3] = {0, 0, 1};
	int					i;

	assert(features_init(train, 3, 3));
	i = 0;
	while (i < 3)
	{
		make_row(&train->rows[i], documents[i], 3);
		train->labels[i] = labels[i];
		i++;
	}
	assert(naive_bayes_train(model, train, 2, 1.0));
	assert(fabs(model->log_prior[0] - log(2.0 / 3)) < 1e-12);
	assert(fabs(model->log_likelihood[0] - log(4.0 / 7)) < 1e-12);
	assert(fabs(model->log_likelihood[2] - log(1.0 / 7)) < 1e-12);
	assert(fabs(model->log_likelihood[5] - log(3.0 / 6)) < 1e-12);
}

/* [0 0 1]: a = log(2/3) + log(1/7) = -2.35, b = log(1/3) + log(1/2) = -1.79 */
/* [0 1 0]: a = log(2/3) + log(2/7) = -1.66, b = log(1/3) + log(1/3) = -2.20 */
static int	predict(const t_naive_bayes *model, float first, float second,
		float third)
{
	t_sparse	row;
	float		values[3];
	int			label;

	values[0] = first;
	values[1] = second;
	values[2] = third;
	make_row(&row, values, 3);
	label = naive_bayes_predict(model, &row);
	sparse_free(&row);
	return (label);
}

int	main(void)
{
	t_naive_bayes	model;
	t_naive_bayes	loaded;
	t_features		train;

	train_example(&model, &train);
	assert(predict(&model, 0, 0, 1) == 1);
	assert(predict(&model, 0, 1, 0) == 0);
	assert(predict(&model, 1, 0, 0) == 0);
	assert(predict(&model, 0, 0, 0) == 0);
	assert(naive_bayes_save(&model, MODEL_FILE));
	assert(naive_bayes_load(&loaded, MODEL_FILE));
	assert(predict(&loaded, 0, 0, 1) == 1);
	assert(loaded.log_likelihood[4] == model.log_likelihood[4]);
	naive_bayes_free(&loaded);
	naive_bayes_free(&model);
	features_free(&train);
	printf("test_naive_bayes: tamam\n");
	return (0);
}
