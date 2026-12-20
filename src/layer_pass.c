#include "layer.h"
#include <string.h>

/* target += factor * source */
static void	add_scaled(double *target, const double *source, double factor,
		size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
	{
		target[i] += factor * source[i];
		i++;
	}
}

/* İleri yayılım, ilk katman: yalnızca belgede geçen kelimelerin */
/* ağırlıkları toplanır, 5000 girdinin sıfır olanları hiç gezilmez. */
void	layer_forward_sparse(const t_layer *layer, const t_sparse *input)
{
	size_t	i;

	memcpy(layer->values, layer->biases,
		layer->output_count * sizeof(double));
	i = 0;
	while (i < input->count)
	{
		add_scaled(layer->values, layer->weights + input->indices[i]
			* layer->output_count, input->values[i], layer->output_count);
		i++;
	}
}

/* İleri yayılım, sonraki katmanlar: girdi önceki katmanın çıktısıdır. */
void	layer_forward_dense(const t_layer *layer, const double *input)
{
	size_t	i;

	memcpy(layer->values, layer->biases,
		layer->output_count * sizeof(double));
	i = 0;
	while (i < layer->input_count)
	{
		add_scaled(layer->values, layer->weights + i * layer->output_count,
			input[i], layer->output_count);
		i++;
	}
}

/* Geri yayılım (zincir kuralı): gizli nöronun hatası, sonraki katmandaki */
/* hataların ağırlıklı toplamıdır. ReLU'nun türevi pozitifte 1, değilse 0. */
void	layer_backward_deltas(const t_layer *layer, const t_layer *next)
{
	const double	*weights;
	double			total;
	size_t			i;
	size_t			o;

	i = 0;
	while (i < layer->output_count)
	{
		total = 0;
		weights = next->weights + i * next->output_count;
		o = 0;
		while (layer->values[i] > 0 && o < next->output_count)
		{
			total += weights[o] * next->deltas[o];
			o++;
		}
		layer->deltas[i++] = total;
	}
}

/* dL/dw = girdi * delta, dL/dbias = delta. Grup boyunca toplanır. */
void	layer_add_gradients_sparse(const t_layer *layer, const t_sparse *input)
{
	size_t	i;

	add_scaled(layer->bias_gradients, layer->deltas, 1, layer->output_count);
	i = 0;
	while (i < input->count)
	{
		add_scaled(layer->weight_gradients + input->indices[i]
			* layer->output_count, layer->deltas, input->values[i],
			layer->output_count);
		layer->touched[input->indices[i]] = 1;
		i++;
	}
}

/* Sonraki katmanların gradyanı: bütün girdiler gezilir. */
void	layer_add_gradients_dense(const t_layer *layer, const double *input)
{
	size_t	i;

	add_scaled(layer->bias_gradients, layer->deltas, 1, layer->output_count);
	i = 0;
	while (i < layer->input_count)
	{
		add_scaled(layer->weight_gradients + i * layer->output_count,
			layer->deltas, input[i], layer->output_count);
		layer->touched[i] = 1;
		i++;
	}
}
