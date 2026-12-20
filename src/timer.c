#include "timer.h"
#include <time.h>

/* Saniye cinsinden geçen süre; yalnızca iki çağrının farkı anlamlıdır. */
double	timer_now(void)
{
	struct timespec	now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return (now.tv_sec + now.tv_nsec / 1e9);
}
