#ifndef SPARSE_H
# define SPARSE_H

# include <stddef.h>

/* Yalnızca sıfır olmayan değerleri tutan vektör; indices artan sıradadır. */
typedef struct s_sparse
{
	int		*indices;
	float	*values;
	size_t	count;
}	t_sparse;

int		sparse_init(t_sparse *vector, size_t capacity);
void	sparse_normalize(t_sparse *vector);
void	sparse_free(t_sparse *vector);

#endif
