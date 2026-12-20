#include "mlp.h"
#include "activation.h"
#include <stdlib.h>

/* sizes: katman boyları, layer_count + 1 tane. Örnek: {5000, 128, 6} iki */
/* katmandır: 128 nöronlu gizli katman ve 6 sınıflı çıkış. */
/* Bellek yetmezse 0 döner. */
int	mlp_init(t_mlp *mlp, const size_t *sizes, int layer_count, uint64_t seed)
{
	t_rng	rng;

	mlp->layer_count = 0;
	mlp->layers = calloc(layer_count, sizeof(*mlp->layers));
	if (!mlp->layers)
		return (0);
	rng_init(&rng, seed);
	while (mlp->layer_count < layer_count)
	{
		if (!layer_init(&mlp->layers[mlp->layer_count],
				sizes[mlp->layer_count], sizes[mlp->layer_count + 1], &rng))
		{
			mlp_free(mlp);
			return (0);
		}
		mlp->layer_count++;
	}
	return (1);
}

/* Bütün katmanları serbest bırakır. */
void	mlp_free(t_mlp *mlp)
{
	while (mlp->layer_count > 0)
		layer_free(&mlp->layers[--mlp->layer_count]);
	free(mlp->layers);
	mlp->layers = NULL;
}

/* İleri yayılım: sınıf olasılıklarını döndürür. Sonuç ağın içindeki */
/* bellektedir, bir sonraki çağrıda değişir. */
const double	*mlp_forward(const t_mlp *mlp, const t_sparse *row)
{
	const t_layer	*layer;
	int				i;

	layer = &mlp->layers[0];
	layer_forward_sparse(layer, row);
	i = 1;
	while (i < mlp->layer_count)
	{
		activation_relu(layer->values, layer->output_count);
		layer_forward_dense(&mlp->layers[i], layer->values);
		layer = &mlp->layers[i++];
	}
	activation_softmax(layer->values, layer->output_count);
	return (layer->values);
}

/* Son ileri yayılımın olasılıkları. */
const double	*mlp_probabilities(const t_mlp *mlp)
{
	return (mlp->layers[mlp->layer_count - 1].values);
}

/* En olası sınıf. Eşitlikte küçük etiket seçilir. */
int	mlp_predict(const void *model, const t_sparse *row)
{
	const t_mlp		*mlp;
	const double	*probabilities;
	size_t			label;
	size_t			best;

	mlp = model;
	probabilities = mlp_forward(mlp, row);
	best = 0;
	label = 1;
	while (label < mlp->layers[mlp->layer_count - 1].output_count)
	{
		if (probabilities[label] > probabilities[best])
			best = label;
		label++;
	}
	return ((int)best);
}

/* Geri yayılım: bir belgenin gradyanlarını ekler, kaybını döndürür. */
/* Softmax + çapraz entropide çıkış hatası sadeleşir: olasılık - hedef. */
double	mlp_backward(const t_mlp *mlp, const t_sparse *row, int label)
{
	const double	*probabilities;
	const t_layer	*layer;
	size_t			o;
	int				i;

	probabilities = mlp_forward(mlp, row);
	i = mlp->layer_count - 1;
	layer = &mlp->layers[i];
	o = 0;
	while (o < layer->output_count)
	{
		layer->deltas[o] = probabilities[o] - (o == (size_t)label);
		o++;
	}
	while (i > 0)
	{
		layer = &mlp->layers[i - 1];
		layer_add_gradients_dense(&mlp->layers[i], layer->values);
		layer_backward_deltas(layer, &mlp->layers[i]);
		i--;
	}
	layer_add_gradients_sparse(&mlp->layers[0], row);
	return (cross_entropy(probabilities, label));
}

/* Biriken gradyanlarla bütün ağırlıkları günceller ve gradyanları sıfırlar. */
void	mlp_step(const t_mlp *mlp, double rate)
{
	int	i;

	i = 0;
	while (i < mlp->layer_count)
		layer_step(&mlp->layers[i++], rate);
}
