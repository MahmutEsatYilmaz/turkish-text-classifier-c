#ifndef MLP_H
# define MLP_H

# include "layer.h"
# include <stdint.h>

/* Gizli katmanlar ReLU, son katman softmax kullanır. */
typedef struct s_mlp
{
	t_layer	*layers;
	int		layer_count;
}	t_mlp;

int				mlp_init(t_mlp *mlp, const size_t *sizes, int layer_count,
					uint64_t seed);
int				mlp_clone(t_mlp *copy, const t_mlp *source);
void			mlp_copy_weights(const t_mlp *target, const t_mlp *source);
void			mlp_free(t_mlp *mlp);
const double	*mlp_forward(const t_mlp *mlp, const t_sparse *row);
const double	*mlp_probabilities(const t_mlp *mlp);
int				mlp_predict(const void *model, const t_sparse *row);
double			mlp_backward(const t_mlp *mlp, const t_sparse *row, int label);
void			mlp_step(const t_mlp *mlp, double rate);

#endif
