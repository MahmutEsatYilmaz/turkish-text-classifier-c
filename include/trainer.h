#ifndef TRAINER_H
# define TRAINER_H

# include "experiment.h"
# include "mlp.h"
# include <stdio.h>

typedef struct s_trainer_options
{
	double		rate;
	size_t		batch_size;
	size_t		epoch_count;
	uint64_t	seed;
}	t_trainer_options;

int	trainer_run(const t_mlp *mlp, const t_experiment *experiment,
		const t_trainer_options *options, FILE *log);

#endif
