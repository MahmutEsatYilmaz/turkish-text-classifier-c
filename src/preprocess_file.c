#include "preprocess_file.h"
#include "binary.h"
#include <string.h>

#define MAGIC "TSPRE001"

/* Her adım için 0 veya 1 yazar. */
int	preprocess_options_write(FILE *file, const t_preprocess_options *options)
{
	return (binary_write(file, MAGIC, strlen(MAGIC))
		&& binary_write_size(file, options->lowercase)
		&& binary_write_size(file, options->remove_stopwords)
		&& binary_write_size(file, options->stem)
		&& binary_write_size(file, options->ascii_lowercase)
		&& binary_write_size(file, options->char_ngrams));
}

/* 0 ve 1 dışındaki bir değer dosyanın bozuk olduğunu gösterir. */
static int	read_flag(FILE *file, int *flag)
{
	size_t	value;

	if (!binary_read_size(file, &value, 1))
		return (0);
	*flag = (int)value;
	return (1);
}

/* preprocess_options_write'ın yazdığını okur; hata olursa 0 döner. */
int	preprocess_options_read(FILE *file, t_preprocess_options *options)
{
	return (binary_check_magic(file, MAGIC)
		&& read_flag(file, &options->lowercase)
		&& read_flag(file, &options->remove_stopwords)
		&& read_flag(file, &options->stem)
		&& read_flag(file, &options->ascii_lowercase)
		&& read_flag(file, &options->char_ngrams));
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	preprocess_options_save(const t_preprocess_options *options,
		const char *path)
{
	FILE	*file;
	int		ok;

	file = fopen(path, "wb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = preprocess_options_write(file, options);
	if (fclose(file) != 0 || !ok)
	{
		fprintf(stderr, "%s: yazılamadı\n", path);
		return (0);
	}
	return (1);
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	preprocess_options_load(t_preprocess_options *options, const char *path)
{
	FILE	*file;
	int		ok;

	file = fopen(path, "rb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = preprocess_options_read(file, options);
	fclose(file);
	if (!ok)
		fprintf(stderr, "%s: geçersiz ön işleme dosyası\n", path);
	return (ok);
}
