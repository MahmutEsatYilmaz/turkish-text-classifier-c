#ifndef SHINGLES_H
# define SHINGLES_H

# include "tokens.h"
# include <stdint.h>

/* Bir metindeki art arda gelen beşli kelime dizilerinin özet değerleri; */
/* sıralı ve tekrarsızdır. */
typedef struct s_shingles
{
	uint64_t	*hashes;
	size_t		count;
}	t_shingles;

int		shingles_create(t_shingles *shingles, const t_tokens *tokens);
double	shingles_similarity(const t_shingles *a, const t_shingles *b);
void	shingles_free(t_shingles *shingles);

#endif
