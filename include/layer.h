#ifndef LAYER_H
# define LAYER_H

# include "rng.h"
# include "sparse.h"

/* Tam bağlı katman: values = biases + girdi * weights. */
/* weights[i * output_count + o]: i. girdiden o. nörona giden ağırlık. */
/* touched[i]: bu grupta i. girdinin gradyanı var mı (yoksa güncellenmez). */
/* deltas: kaybın nöron toplamlarına göre türevi (geri yayılımda dolar). */
typedef struct s_layer
{
	size_t	input_count;
	size_t	output_count;
	double	*weights;
	double	*biases;
	double	*weight_gradients;
	double	*bias_gradients;
	char	*touched;
	double	*values;
	double	*deltas;
}	t_layer;

int		layer_init(t_layer *layer, size_t input_count, size_t output_count,
			t_rng *rng);
void	layer_free(t_layer *layer);
void	layer_forward_sparse(const t_layer *layer, const t_sparse *input);
void	layer_forward_dense(const t_layer *layer, const double *input);
void	layer_backward_deltas(const t_layer *layer, const t_layer *next);
void	layer_add_gradients_sparse(const t_layer *layer,
			const t_sparse *input);
void	layer_add_gradients_dense(const t_layer *layer, const double *input);
void	layer_step(const t_layer *layer, double rate);

#endif
