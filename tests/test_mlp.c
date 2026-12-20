#include "mlp.h"
#include "activation.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define STEP 1e-5
#define TOLERANCE 1e-6

/* Girdi [1, 2]; gizli: [1*1 + 2*0.5, -1*1 + 0.5] = [2, -0.5], ReLU [2, 0] */
/* Çıkış skorları [2*0.5, 2*-0.5] = [1, -1], softmax p0 = 1/(1+e^-2) = 0.8808 */
/* Doğru sınıf 1: kayıp = -log(1 - p0) = 2.1269 */
/* Çıkış hatası [p0, -p0]; gizli hata [0.5*p0 + 0.5*p0, 0] = [p0, 0] */
static void	test_hand_example(t_sparse *row)
{
	static const double	hidden[] = {1, -1, 0.5, 0};
	static const double	output[] = {0.5, -0.5, 9, 9};
	static const size_t	sizes[] = {2, 2, 2};
	t_mlp				mlp;
	double				p0;

	assert(mlp_init(&mlp, sizes, 2, 1));
	memcpy(mlp.layers[0].weights, hidden, sizeof(hidden));
	memcpy(mlp.layers[1].weights, output, sizeof(output));
	mlp.layers[0].biases[1] = 0.5;
	p0 = 1 / (1 + exp(-2));
	assert(fabs(mlp_backward(&mlp, row, 1) + log(1 - p0)) < 1e-12);
	assert(mlp_predict(&mlp, row) == 0);
	assert(fabs(mlp.layers[1].weight_gradients[0] - 2 * p0) < 1e-12);
	assert(fabs(mlp.layers[0].weight_gradients[2] - 2 * p0) < 1e-12);
	assert(mlp.layers[0].weight_gradients[3] == 0);
	mlp_step(&mlp, 0.1);
	assert(fabs(mlp.layers[0].weights[2] - (0.5 - 0.2 * p0)) < 1e-12);
	assert(mlp.layers[0].weight_gradients[2] == 0);
	mlp_free(&mlp);
}

/* Sayısal türev (L(w + e) - L(w - e)) / 2e, geri yayılımın gradyanıyla */
/* aynı olmalıdır. En büyük farkı döndürür. */
static double	compare(const t_mlp *mlp, const t_sparse *row, double *weight,
		double gradient)
{
	double	saved;
	double	above;
	double	below;

	saved = *weight;
	*weight = saved + STEP;
	above = cross_entropy(mlp_forward(mlp, row), 2);
	*weight = saved - STEP;
	below = cross_entropy(mlp_forward(mlp, row), 2);
	*weight = saved;
	return (fabs((above - below) / (2 * STEP) - gradient));
}

/* İki gizli katmanlı ağda bütün ağırlıkları ve bias'ları denetler. */
static void	test_gradients(const t_sparse *row)
{
	static const size_t	sizes[] = {2, 7, 5, 3};
	t_mlp				mlp;
	const t_layer		*layer;
	double				worst;
	size_t				i;

	assert(mlp_init(&mlp, sizes, 3, 42));
	mlp_backward(&mlp, row, 2);
	worst = 0;
	layer = mlp.layers;
	while (layer < mlp.layers + mlp.layer_count)
	{
		i = 0;
		while (i < layer->input_count * layer->output_count)
		{
			worst = fmax(worst, compare(&mlp, row, &layer->weights[i],
						layer->weight_gradients[i]));
			i++;
		}
		i = 0;
		while (i < layer->output_count)
		{
			worst = fmax(worst, compare(&mlp, row, &layer->biases[i],
						layer->bias_gradients[i]));
			i++;
		}
		layer++;
	}
	printf("gradyan kontrolü: en büyük fark %.1e\n", worst);
	assert(worst < TOLERANCE);
	mlp_free(&mlp);
}

/* Büyük skorlarda e^z taşmamalı, olasılıkların toplamı 1 olmalıdır. */
static void	test_softmax(void)
{
	double	values[3];

	values[0] = 1000;
	values[1] = 1000;
	values[2] = -1000;
	activation_softmax(values, 3);
	assert(fabs(values[0] - 0.5) < 1e-12 && fabs(values[1] - 0.5) < 1e-12);
	assert(values[2] == 0 && isfinite(cross_entropy(values, 2)));
}

int	main(void)
{
	t_sparse	row;

	assert(sparse_init(&row, 2));
	row.indices[0] = 0;
	row.indices[1] = 1;
	row.values[0] = 1;
	row.values[1] = 2;
	row.count = 2;
	test_softmax();
	test_hand_example(&row);
	test_gradients(&row);
	sparse_free(&row);
	printf("test_mlp: tamam\n");
	return (0);
}
