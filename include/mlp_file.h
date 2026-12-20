#ifndef MLP_FILE_H
# define MLP_FILE_H

# include "mlp.h"
# include <stdio.h>

int	mlp_write(FILE *file, const t_mlp *mlp);
int	mlp_read(FILE *file, t_mlp *mlp);
int	mlp_save(const t_mlp *mlp, const char *path);
int	mlp_load(t_mlp *mlp, const char *path);

#endif
