#include "early_stop.h"
#include <assert.h>
#include <stdio.h>

/* Kayıplar: 3, 2, 5, 4, 2. Sabır 3 ise en iyi 2. epoch'tur ve 5. epoch'ta */
/* durulur (eşit kayıp iyileşme sayılmaz). Ağın ilk ağırlığına epoch */
/* numarası yazılır, sonunda 2'ye dönmesi beklenir. */
int	main(void)
{
	static const size_t	sizes[] = {2, 3, 2};
	static const double	losses[] = {3, 2, 5, 4, 2};
	t_early_stop		stop;
	t_mlp				mlp;
	size_t				epoch;

	assert(mlp_init(&mlp, sizes, 2, 1));
	assert(early_stop_init(&stop, &mlp, 3));
	epoch = 1;
	while (epoch <= 5)
	{
		mlp.layers[0].weights[0] = epoch;
		mlp.layers[1].biases[1] = epoch;
		assert(early_stop_update(&stop, &mlp, losses[epoch - 1], epoch)
			== (epoch == 5));
		epoch++;
	}
	assert(stop.best_epoch == 2 && stop.best_loss == 2);
	early_stop_restore(&stop, &mlp);
	assert(mlp.layers[0].weights[0] == 2 && mlp.layers[1].biases[1] == 2);
	early_stop_free(&stop);
	mlp_free(&mlp);
	printf("test_early_stop: tamam\n");
	return (0);
}
