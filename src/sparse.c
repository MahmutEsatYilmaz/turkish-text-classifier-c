#include "sparse.h"
#include <math.h>
#include <stdlib.h>

/* Boş vektöre capacity kadar yer açar; bellek yetmezse 0 döner. */
int	sparse_init(t_sparse *vector, size_t capacity)
{
	vector->count = 0;
	vector->indices = malloc((capacity + 1) * sizeof(*vector->indices));
	vector->values = malloc((capacity + 1) * sizeof(*vector->values));
	if (vector->indices && vector->values)
		return (1);
	sparse_free(vector);
	return (0);
}

/* Vektörü uzunluğuna (L2 normu) böler; sıfır vektöre dokunmaz. */
void	sparse_normalize(t_sparse *vector)
{
	double	sum;
	double	norm;
	size_t	i;

	sum = 0;
	i = 0;
	while (i < vector->count)
	{
		sum += (double)vector->values[i] * vector->values[i];
		i++;
	}
	if (sum == 0)
		return ;
	norm = sqrt(sum);
	i = 0;
	while (i < vector->count)
	{
		vector->values[i] = (float)(vector->values[i] / norm);
		i++;
	}
}

/* Vektörün belleğini bırakır. */
void	sparse_free(t_sparse *vector)
{
	free(vector->indices);
	free(vector->values);
	vector->indices = NULL;
	vector->values = NULL;
	vector->count = 0;
}
