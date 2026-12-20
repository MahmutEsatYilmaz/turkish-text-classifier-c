#include "mlp_file.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MODEL_FILE "build/tests/mlp.bin"

/* Kaydedilip yüklenen ağın bütün ağırlıkları birebir aynı olmalıdır. */
static void	check_same(const t_mlp *first, const t_mlp *second)
{
	const t_layer	*layer;
	int				i;

	assert(first->layer_count == second->layer_count);
	i = 0;
	while (i < first->layer_count)
	{
		layer = &first->layers[i];
		assert(layer->input_count == second->layers[i].input_count);
		assert(layer->output_count == second->layers[i].output_count);
		assert(memcmp(layer->weights, second->layers[i].weights,
				layer->input_count * layer->output_count
				* sizeof(double)) == 0);
		assert(memcmp(layer->biases, second->layers[i].biases,
				layer->output_count * sizeof(double)) == 0);
		i++;
	}
}

int	main(void)
{
	static const size_t	sizes[] = {6, 4, 3, 2};
	t_mlp				mlp;
	t_mlp				loaded;

	assert(mlp_init(&mlp, sizes, 3, 7));
	mlp.layers[1].biases[2] = 0.25;
	assert(mlp_save(&mlp, MODEL_FILE));
	assert(mlp_load(&loaded, MODEL_FILE));
	check_same(&mlp, &loaded);
	mlp_free(&loaded);
	assert(truncate(MODEL_FILE, 100) == 0);
	assert(!mlp_load(&loaded, MODEL_FILE));
	mlp_free(&mlp);
	printf("test_mlp_file: tamam\n");
	return (0);
}
