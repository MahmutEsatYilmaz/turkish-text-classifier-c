#include "rng.h"

/* Aynı seed her zaman aynı sayı dizisini verir. */
void	rng_init(t_rng *rng, uint64_t seed)
{
	rng->state = seed;
}

/* splitmix64: aynı seed her bilgisayarda aynı sayıları üretir, rand() ise */
/* sistemden sisteme değişir. */
uint64_t	rng_next(t_rng *rng)
{
	uint64_t	value;

	rng->state += 0x9E3779B97F4A7C15;
	value = rng->state;
	value = (value ^ (value >> 30)) * 0xBF58476D1CE4E5B9;
	value = (value ^ (value >> 27)) * 0x94D049BB133111EB;
	return (value ^ (value >> 31));
}

/* [0, 1) aralığında ondalıklı sayı; double'ın 53 bitinin hepsi kullanılır. */
double	rng_uniform(t_rng *rng)
{
	return ((rng_next(rng) >> 11) * 0x1.0p-53);
}

/* [0, limit) aralığında bir sayı döndürür. limit 2^64'ten çok küçük olduğu */
/* için kalan almanın yarattığı sapma önemsizdir. */
size_t	rng_below(t_rng *rng, size_t limit)
{
	return (rng_next(rng) % limit);
}

/* Fisher-Yates karıştırma: her sıralama eşit olasılıklıdır. */
void	rng_shuffle(t_rng *rng, size_t *items, size_t count)
{
	size_t	i;
	size_t	j;
	size_t	saved;

	i = count;
	while (i > 1)
	{
		j = rng_below(rng, i);
		i--;
		saved = items[i];
		items[i] = items[j];
		items[j] = saved;
	}
}
