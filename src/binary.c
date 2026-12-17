#include "binary.h"
#include <string.h>

#define MAX_MAGIC 16

int	binary_write(FILE *file, const void *data, size_t size)
{
	return (fwrite(data, 1, size, file) == size);
}

int	binary_read(FILE *file, void *data, size_t size)
{
	return (fread(data, 1, size, file) == size);
}

int	binary_write_size(FILE *file, size_t value)
{
	uint64_t	number;

	number = value;
	return (binary_write(file, &number, sizeof(number)));
}

/* limit'ten büyük değer dosyanın bozuk olduğunu gösterir. */
int	binary_read_size(FILE *file, size_t *value, size_t limit)
{
	uint64_t	number;

	if (!binary_read(file, &number, sizeof(number)) || number > limit)
		return (0);
	*value = (size_t)number;
	return (1);
}

/* Dosyanın beklenen türde olduğunu ilk baytlarından anlar. */
int	binary_check_magic(FILE *file, const char *magic)
{
	char	actual[MAX_MAGIC];
	size_t	length;

	length = strlen(magic);
	if (length > MAX_MAGIC || !binary_read(file, actual, length))
		return (0);
	return (memcmp(actual, magic, length) == 0);
}
