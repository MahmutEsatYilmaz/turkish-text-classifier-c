#ifndef MLP_FILE_H
# define MLP_FILE_H

# include "mlp.h"

int	mlp_save(const t_mlp *mlp, const char *path);
int	mlp_load(t_mlp *mlp, const char *path);

#endif
