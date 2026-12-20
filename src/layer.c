#include "layer.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* He başlatması: ağırlıklar [-sınır, sınır] aralığında rastgele, */
/* sınır = karekök(6 / girdi sayısı). Hepsi aynı olsaydı bütün nöronlar */
/* aynı şeyi öğrenirdi; büyük olsaydı eğitim dengesizleşirdi. */
static void	randomize_weights(t_layer *layer, t_rng *rng)
{
	double	limit;
	size_t	count;
	size_t	i;

	limit = sqrt(6.0 / layer->input_count);
	count = layer->input_count * layer->output_count;
	i = 0;
	while (i < count)
		layer->weights[i++] = limit * (2 * rng_uniform(rng) - 1);
}

/* Bias'lar 0'dan başlar. Bellek yetmezse 0 döner. */
int	layer_init(t_layer *layer, size_t input_count, size_t output_count,
		t_rng *rng)
{
	size_t	weight_count;

	weight_count = input_count * output_count;
	layer->input_count = input_count;
	layer->output_count = output_count;
	layer->weights = calloc(weight_count, sizeof(double));
	layer->biases = calloc(output_count, sizeof(double));
	layer->weight_gradients = calloc(weight_count, sizeof(double));
	layer->bias_gradients = calloc(output_count, sizeof(double));
	layer->touched = calloc(input_count, sizeof(char));
	layer->values = calloc(output_count, sizeof(double));
	layer->deltas = calloc(output_count, sizeof(double));
	if (!layer->weights || !layer->biases || !layer->weight_gradients
		|| !layer->bias_gradients || !layer->touched || !layer->values
		|| !layer->deltas)
	{
		layer_free(layer);
		return (0);
	}
	randomize_weights(layer, rng);
	return (1);
}

/* calloc yarıda kaldıysa da güvenle çağrılabilir. */
void	layer_free(t_layer *layer)
{
	free(layer->weights);
	free(layer->biases);
	free(layer->weight_gradients);
	free(layer->bias_gradients);
	free(layer->touched);
	free(layer->values);
	free(layer->deltas);
	memset(layer, 0, sizeof(*layer));
}

/* values = values - rate * gradients; gradyanlar sonraki grup için */
/* sıfırlanır. */
static void	update(double *values, double *gradients, double rate, size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
	{
		values[i] -= rate * gradients[i];
		gradients[i] = 0;
		i++;
	}
}

/* rate: öğrenme hızı / gruptaki belge sayısı. Grupta hiç geçmeyen */
/* kelimelerin gradyanı 0'dır, o satırlar atlanır. */
void	layer_step(const t_layer *layer, double rate)
{
	size_t	row;
	size_t	i;

	i = 0;
	while (i < layer->input_count)
	{
		row = i * layer->output_count;
		if (layer->touched[i])
			update(layer->weights + row, layer->weight_gradients + row, rate,
				layer->output_count);
		layer->touched[i++] = 0;
	}
	update(layer->biases, layer->bias_gradients, rate, layer->output_count);
}
