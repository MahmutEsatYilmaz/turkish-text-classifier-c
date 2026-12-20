#ifndef EARLY_STOP_H
# define EARLY_STOP_H

# include "mlp.h"

/* best: doğrulama kaybının en düşük olduğu epoch'taki ağın kopyası. */
typedef struct s_early_stop
{
	t_mlp	best;
	double	best_loss;
	size_t	best_epoch;
	size_t	patience;
}	t_early_stop;

int		early_stop_init(t_early_stop *stop, const t_mlp *mlp, size_t patience);
int		early_stop_update(t_early_stop *stop, const t_mlp *mlp, double loss,
			size_t epoch);
void	early_stop_restore(const t_early_stop *stop, const t_mlp *mlp);
void	early_stop_free(t_early_stop *stop);

#endif
