#include "mlp_file.h"
#include "binary.h"
#include <stdio.h>
#include <string.h>

#define MAGIC "TSMLP001"
#define MAX_LAYERS 16
#define MAX_LAYER_SIZE 1000000

/* Önce katman sayısı ve boyları, sonra her katmanın ağırlık ve bias'ları. */
static int	write_model(FILE *file, const t_mlp *mlp)
{
	const t_layer	*layer;
	int				ok;
	int				i;

	ok = binary_write(file, MAGIC, strlen(MAGIC))
		&& binary_write_size(file, mlp->layer_count)
		&& binary_write_size(file, mlp->layers[0].input_count);
	i = 0;
	while (ok && i < mlp->layer_count)
		ok = binary_write_size(file, mlp->layers[i++].output_count);
	i = 0;
	while (ok && i < mlp->layer_count)
	{
		layer = &mlp->layers[i++];
		ok = binary_write(file, layer->weights, layer->input_count
				* layer->output_count * sizeof(double))
			&& binary_write(file, layer->biases,
				layer->output_count * sizeof(double));
	}
	return (ok);
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	mlp_save(const t_mlp *mlp, const char *path)
{
	FILE	*file;
	int		ok;

	file = fopen(path, "wb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = write_model(file, mlp);
	if (fclose(file) != 0 || !ok)
	{
		fprintf(stderr, "%s: yazılamadı\n", path);
		return (0);
	}
	return (1);
}

/* Boyları okur ve o boylarda bir ağ açar. */
static int	read_shape(FILE *file, t_mlp *mlp)
{
	size_t	sizes[MAX_LAYERS + 1];
	size_t	layer_count;
	size_t	i;

	if (!binary_check_magic(file, MAGIC)
		|| !binary_read_size(file, &layer_count, MAX_LAYERS)
		|| layer_count == 0)
		return (0);
	i = 0;
	while (i <= layer_count)
	{
		if (!binary_read_size(file, &sizes[i], MAX_LAYER_SIZE)
			|| sizes[i] == 0)
			return (0);
		i++;
	}
	return (mlp_init(mlp, sizes, (int)layer_count, 0));
}

static int	read_weights(FILE *file, const t_mlp *mlp)
{
	const t_layer	*layer;
	int				ok;
	int				i;

	ok = 1;
	i = 0;
	while (ok && i < mlp->layer_count)
	{
		layer = &mlp->layers[i++];
		ok = binary_read(file, layer->weights, layer->input_count
				* layer->output_count * sizeof(double))
			&& binary_read(file, layer->biases,
				layer->output_count * sizeof(double));
	}
	return (ok);
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	mlp_load(t_mlp *mlp, const char *path)
{
	FILE	*file;
	int		ok;

	file = fopen(path, "rb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = read_shape(file, mlp);
	if (ok && !read_weights(file, mlp))
	{
		mlp_free(mlp);
		ok = 0;
	}
	fclose(file);
	if (!ok)
		fprintf(stderr, "%s: geçersiz sinir ağı dosyası\n", path);
	return (ok);
}
