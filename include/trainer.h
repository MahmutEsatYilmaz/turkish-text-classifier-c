#ifndef TRAINER_H
# define TRAINER_H

# include "experiment.h"
# include "mlp.h"
# include <stdio.h>

/* patience 0 ise erken durdurma yapılmaz, son epoch'un ağı kalır. */
typedef struct s_trainer_options
{
	double		rate;
	size_t		batch_size;
	size_t		epoch_count;
	size_t		patience;
	uint64_t	seed;
}	t_trainer_options;

int	trainer_run(const t_mlp *mlp, const t_experiment *experiment,
		const t_trainer_options *options, FILE *log);

#endif
