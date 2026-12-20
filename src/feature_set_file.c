#include "binary.h"
#include "feature_set.h"
#include <stdlib.h>
#include <string.h>

#define MAGIC "TSVEC001"
#define MAX_ROWS 100000000
#define MAX_DIMENSION 100000000

/* Bir belge: etiket, dolu değer sayısı, index'ler ve değerler. */
static int	write_row(FILE *file, const t_sparse *row, int label)
{
	return (binary_write(file, &label, sizeof(label))
		&& binary_write_size(file, row->count)
		&& binary_write(file, row->indices, row->count * sizeof(int))
		&& binary_write(file, row->values, row->count * sizeof(float)));
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	features_save(const t_features *features, const char *path)
{
	FILE	*file;
	size_t	i;
	int		ok;

	file = fopen(path, "wb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = binary_write(file, MAGIC, strlen(MAGIC))
		&& binary_write_size(file, features->count)
		&& binary_write_size(file, features->dimension);
	i = 0;
	while (ok && i < features->count)
	{
		ok = write_row(file, &features->rows[i], features->labels[i]);
		i++;
	}
	if (fclose(file) != 0 || !ok)
	{
		fprintf(stderr, "%s: yazılamadı\n", path);
		return (0);
	}
	return (1);
}

/* Satırı okur; sözlük dışı index içeren satır geçersizdir. */
static int	read_row(FILE *file, t_sparse *row, int *label, size_t dimension)
{
	size_t	count;
	size_t	i;

	if (!binary_read(file, label, sizeof(*label))
		|| !binary_read_size(file, &count, dimension)
		|| !sparse_init(row, count)
		|| !binary_read(file, row->indices, count * sizeof(int))
		|| !binary_read(file, row->values, count * sizeof(float)))
		return (0);
	row->count = count;
	i = 0;
	while (i < count)
	{
		if (row->indices[i] < 0 || (size_t)row->indices[i] >= dimension)
			return (0);
		i++;
	}
	return (1);
}

/* Başlığı ve bütün satırları okur; hata olursa bellek bırakmaz. */
static int	read_features(FILE *file, t_features *features)
{
	size_t	count;
	size_t	dimension;
	size_t	i;

	if (!binary_check_magic(file, MAGIC)
		|| !binary_read_size(file, &count, MAX_ROWS)
		|| !binary_read_size(file, &dimension, MAX_DIMENSION)
		|| !features_init(features, count, dimension))
		return (0);
	i = 0;
	while (i < count)
	{
		if (!read_row(file, &features->rows[i], &features->labels[i],
				dimension))
		{
			features_free(features);
			return (0);
		}
		i++;
	}
	return (1);
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	features_load(t_features *features, const char *path)
{
	FILE	*file;
	int		ok;

	file = fopen(path, "rb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = read_features(file, features);
	if (!ok)
		fprintf(stderr, "%s: geçersiz vektör dosyası\n", path);
	fclose(file);
	return (ok);
}
