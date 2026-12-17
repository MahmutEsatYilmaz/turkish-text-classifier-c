#include "feature_set.h"
#include <stdlib.h>
#include <string.h>

/* count adet boş satır açar; bellek yetmezse 0 döner. */
int	features_init(t_features *features, size_t count, size_t dimension)
{
	features->count = count;
	features->dimension = dimension;
	features->rows = calloc(count + 1, sizeof(*features->rows));
	features->labels = calloc(count + 1, sizeof(*features->labels));
	if (features->rows && features->labels)
		return (1);
	free(features->rows);
	free(features->labels);
	memset(features, 0, sizeof(*features));
	return (0);
}

void	features_free(t_features *features)
{
	size_t	i;

	i = 0;
	while (i < features->count)
		sparse_free(&features->rows[i++]);
	free(features->rows);
	free(features->labels);
	memset(features, 0, sizeof(*features));
}
