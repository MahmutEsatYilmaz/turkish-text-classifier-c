#include "mlp.h"
#include <stdlib.h>
#include <string.h>

/* Aynı boydaki iki ağ arasında ağırlıkları ve bias'ları kopyalar. */
void	mlp_copy_weights(const t_mlp *target, const t_mlp *source)
{
	const t_layer	*layer;
	int				i;

	i = 0;
	while (i < source->layer_count)
	{
		layer = &source->layers[i];
		memcpy(target->layers[i].weights, layer->weights,
			layer->input_count * layer->output_count * sizeof(double));
		memcpy(target->layers[i].biases, layer->biases,
			layer->output_count * sizeof(double));
		i++;
	}
}

/* source ile aynı boy ve ağırlıklarda yeni bir ağ açar. Bellek yetmezse 0. */
int	mlp_clone(t_mlp *copy, const t_mlp *source)
{
	size_t	*sizes;
	int		ok;
	int		i;

	sizes = malloc((source->layer_count + 1) * sizeof(*sizes));
	if (!sizes)
		return (0);
	sizes[0] = source->layers[0].input_count;
	i = 0;
	while (i < source->layer_count)
	{
		sizes[i + 1] = source->layers[i].output_count;
		i++;
	}
	ok = mlp_init(copy, sizes, source->layer_count, 0);
	if (ok)
		mlp_copy_weights(copy, source);
	free(sizes);
	return (ok);
}
