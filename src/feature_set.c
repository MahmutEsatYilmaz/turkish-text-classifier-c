#include "feature_set.h"
#include "rng.h"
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

/* Bütün satırları ve etiketleri serbest bırakır. */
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

/* Rastgele count satır bırakır, gerisini siler. count zaten büyükse */
/* bir şey yapmaz. */
void	features_sample(t_features *features, size_t count, uint64_t seed)
{
	t_rng		rng;
	t_sparse	row;
	size_t		picked;
	int			label;

	rng_init(&rng, seed);
	while (features->count > count)
	{
		picked = rng_below(&rng, features->count);
		features->count--;
		row = features->rows[picked];
		label = features->labels[picked];
		features->rows[picked] = features->rows[features->count];
		features->labels[picked] = features->labels[features->count];
		features->rows[features->count] = row;
		features->labels[features->count] = label;
		sparse_free(&features->rows[features->count]);
	}
}
