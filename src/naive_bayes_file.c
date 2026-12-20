#include "binary.h"
#include "naive_bayes.h"
#include <stdio.h>
#include <string.h>

#define MAGIC "TSNB0001"
#define MAX_CLASSES 10000
#define MAX_DIMENSION 100000000

/* Önce boylar, sonra log olasılıklar. */
static int	write_model(FILE *file, const t_naive_bayes *model)
{
	return (binary_write(file, MAGIC, strlen(MAGIC))
		&& binary_write_size(file, model->class_count)
		&& binary_write_size(file, model->dimension)
		&& binary_write(file, model->log_prior,
			model->class_count * sizeof(double))
		&& binary_write(file, model->log_likelihood,
			model->class_count * model->dimension * sizeof(double)));
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	naive_bayes_save(const t_naive_bayes *model, const char *path)
{
	FILE	*file;
	int		ok;

	file = fopen(path, "wb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = write_model(file, model);
	if (fclose(file) != 0 || !ok)
	{
		fprintf(stderr, "%s: yazılamadı\n", path);
		return (0);
	}
	return (1);
}

/* Boyları okuyup modeli açar ve doldurur; hata olursa 0 döner. */
static int	read_model(FILE *file, t_naive_bayes *model)
{
	size_t	class_count;
	size_t	dimension;

	if (!binary_check_magic(file, MAGIC)
		|| !binary_read_size(file, &class_count, MAX_CLASSES)
		|| !binary_read_size(file, &dimension, MAX_DIMENSION)
		|| class_count == 0
		|| !naive_bayes_init(model, (int)class_count, dimension))
		return (0);
	if (binary_read(file, model->log_prior, class_count * sizeof(double))
		&& binary_read(file, model->log_likelihood,
			class_count * dimension * sizeof(double)))
		return (1);
	naive_bayes_free(model);
	return (0);
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	naive_bayes_load(t_naive_bayes *model, const char *path)
{
	FILE	*file;
	int		ok;

	file = fopen(path, "rb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = read_model(file, model);
	fclose(file);
	if (!ok)
		fprintf(stderr, "%s: geçersiz Naive Bayes dosyası\n", path);
	return (ok);
}
