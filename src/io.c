#include "io.h"
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

/* "directory/name" yolunu oluşturur; sonucu çağıran serbest bırakır. */
char	*io_join_path(const char *directory, const char *name)
{
	char	*path;
	int		length;

	length = snprintf(NULL, 0, "%s/%s", directory, name);
	if (length < 0)
		return (NULL);
	path = malloc(length + 1);
	if (path)
		snprintf(path, length + 1, "%s/%s", directory, name);
	return (path);
}

/* Açık dosyanın bayt sayısını döndürür ve başa sarar; hata olursa -1. */
static long	get_file_size(FILE *file)
{
	long	size;

	if (fseek(file, 0, SEEK_END) != 0)
		return (-1);
	size = ftell(file);
	if (fseek(file, 0, SEEK_SET) != 0)
		return (-1);
	return (size);
}

/* Açık dosyanın tamamını okur ve sonuna '\0' koyar; hata olursa NULL. */
static char	*read_stream(FILE *file, size_t *size)
{
	char	*content;
	long	length;

	length = get_file_size(file);
	if (length < 0)
		return (NULL);
	content = malloc(length + 1);
	if (!content)
		return (NULL);
	if (fread(content, 1, length, file) != (size_t)length)
	{
		free(content);
		return (NULL);
	}
	content[length] = '\0';
	*size = length;
	return (content);
}

/* Dosyanın içeriğini döndürür; hata olursa mesaj yazar ve NULL döner. */
char	*io_read_file(const char *path, size_t *size)
{
	FILE	*file;
	char	*content;

	file = fopen(path, "rb");
	if (!file)
	{
		perror(path);
		return (NULL);
	}
	content = read_stream(file, size);
	if (!content)
		fprintf(stderr, "%s: okunamadı\n", path);
	fclose(file);
	return (content);
}

/* Klasör zaten varsa sorun değildir. Hata olursa mesaj yazar, 0 döner. */
int	io_make_directory(const char *path)
{
	if (mkdir(path, 0755) == 0 || errno == EEXIST)
		return (1);
	perror(path);
	return (0);
}

/* Yalnızca rakamlardan oluşan metni sayıya çevirir; geçersizse 0 döner. */
int	io_parse_size(const char *text, size_t *value)
{
	char	*end;

	if (text[0] < '0' || text[0] > '9')
		return (0);
	errno = 0;
	*value = strtoull(text, &end, 10);
	return (*end == '\0' && errno == 0);
}

/* "0.5" gibi sonlu ve pozitif bir sayı bekler; geçersizse 0 döner. */
int	io_parse_positive(const char *text, double *value)
{
	char	*end;

	*value = strtod(text, &end);
	return (end != text && *end == '\0' && isfinite(*value) && *value > 0);
}
