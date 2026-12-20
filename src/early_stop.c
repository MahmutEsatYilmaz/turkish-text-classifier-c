#include "early_stop.h"
#include <math.h>

/* patience: kayıp kaç epoch iyileşmezse durulacağı. Bellek yetmezse 0. */
int	early_stop_init(t_early_stop *stop, const t_mlp *mlp, size_t patience)
{
	stop->best_loss = INFINITY;
	stop->best_epoch = 0;
	stop->patience = patience;
	return (mlp_clone(&stop->best, mlp));
}

/* Kayıp en düşük değerindeyse ağırlıkları saklar. Eğitim durmalıysa 1 döner. */
int	early_stop_update(t_early_stop *stop, const t_mlp *mlp, double loss,
		size_t epoch)
{
	if (loss < stop->best_loss)
	{
		stop->best_loss = loss;
		stop->best_epoch = epoch;
		mlp_copy_weights(&stop->best, mlp);
	}
	return (epoch - stop->best_epoch >= stop->patience);
}

/* Ağı en iyi epoch'taki haline döndürür. */
void	early_stop_restore(const t_early_stop *stop, const t_mlp *mlp)
{
	mlp_copy_weights(mlp, &stop->best);
}

/* Saklanan en iyi ağı serbest bırakır. */
void	early_stop_free(t_early_stop *stop)
{
	mlp_free(&stop->best);
}
