#ifndef MLP_OPTIONS_H
# define MLP_OPTIONS_H

# include "trainer.h"

# define MAX_HIDDEN_LAYERS 4

/* train_limit 0 değilse eğitimin yalnızca o kadar belgesi kullanılır. */
/* model_path NULL değilse eğitilen ağ bu dosyaya yazılır. */
typedef struct s_mlp_options
{
	size_t				hidden_sizes[MAX_HIDDEN_LAYERS];
	int					hidden_count;
	size_t				train_limit;
	const char			*model_path;
	t_trainer_options	trainer;
}	t_mlp_options;

int		mlp_options_parse(t_mlp_options *options, int ac, char **av);
void	mlp_options_name(const t_mlp_options *options, char *name, size_t size);

#endif
