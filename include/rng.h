#ifndef RNG_H
# define RNG_H

# include <stddef.h>
# include <stdint.h>

typedef struct s_rng
{
	uint64_t	state;
}	t_rng;

void		rng_init(t_rng *rng, uint64_t seed);
uint64_t	rng_next(t_rng *rng);
double		rng_uniform(t_rng *rng);
size_t		rng_below(t_rng *rng, size_t limit);
void		rng_shuffle(t_rng *rng, size_t *items, size_t count);

#endif
