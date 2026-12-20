#ifndef FEATURE_SET_H
# define FEATURE_SET_H

# include "sparse.h"
# include <stdint.h>

/* Belgelerin vektörleri ve etiketleri; labels[i], rows[i]'ye aittir. */
/* dimension: vektör boyu, yani sözlükteki kelime sayısı. */
typedef struct s_features
{
	t_sparse	*rows;
	int			*labels;
	size_t		count;
	size_t		dimension;
}	t_features;

int		features_init(t_features *features, size_t count, size_t dimension);
void	features_free(t_features *features);
void	features_sample(t_features *features, size_t count, uint64_t seed);
int		features_save(const t_features *features, const char *path);
int		features_load(t_features *features, const char *path);

#endif
