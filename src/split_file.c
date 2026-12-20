#include "split_file.h"
#include <inttypes.h>
#include <stdio.h>

#define PATH_SIZE 4096
#define HEADER_FORMAT "# toplam belge: %zu\n"

/* Örnek: data/splits/seed42_train.txt. Hata olursa mesaj yazar. */
static FILE	*open_part(const char *directory, uint64_t seed, int part,
		const char *mode)
{
	static const char *const	names[PART_COUNT] = {"train", "val", "test"};
	char						path[PATH_SIZE];
	FILE						*file;
	int							length;

	length = snprintf(path, sizeof(path), "%s/seed%" PRIu64 "_%s.txt",
			directory, seed, names[part]);
	if (length < 0 || (size_t)length >= sizeof(path))
	{
		fprintf(stderr, "%s: yol çok uzun\n", directory);
		return (NULL);
	}
	file = fopen(path, mode);
	if (!file)
		perror(path);
	return (file);
}

/* Bir parçanın belge numaralarını satır satır yazar. */
static int	write_part(FILE *file, const t_index_list *list,
		size_t document_count)
{
	size_t	i;
	int		ok;

	fprintf(file, HEADER_FORMAT, document_count);
	i = 0;
	while (i < list->count)
		fprintf(file, "%zu\n", list->items[i++]);
	ok = !ferror(file);
	if (fclose(file) != 0)
		ok = 0;
	return (ok);
}

/* Her parçayı kendi dosyasına yazar. Hata olursa 0 döner. */
int	split_save(const t_split *split, const char *directory, uint64_t seed,
		size_t document_count)
{
	FILE	*file;
	int		part;

	part = 0;
	while (part < PART_COUNT)
	{
		file = open_part(directory, seed, part, "w");
		if (!file)
			return (0);
		if (!write_part(file, &split->parts[part], document_count))
		{
			fprintf(stderr, "%s: bölünme yazılamadı\n", directory);
			return (0);
		}
		part++;
	}
	return (1);
}

/* list'te document_count kadar yer olmalıdır. Geçersiz dosyada 0 döner. */
static int	read_part(FILE *file, t_index_list *list, size_t document_count)
{
	size_t	total;
	size_t	index;
	int		matched;

	if (fscanf(file, HEADER_FORMAT, &total) != 1 || total != document_count)
		return (0);
	matched = fscanf(file, "%zu", &index);
	while (matched == 1)
	{
		if (index >= document_count || list->count == document_count)
			return (0);
		list->items[list->count++] = index;
		matched = fscanf(file, "%zu", &index);
	}
	return (matched == EOF && !ferror(file));
}

/* Kayıtlı üç parçayı yükler. Hata olursa 0 döner. */
int	split_load(t_split *split, const char *directory, uint64_t seed,
		size_t document_count)
{
	FILE	*file;
	int		part;
	int		ok;

	if (!split_init(split, document_count))
		return (0);
	ok = 1;
	part = 0;
	while (ok && part < PART_COUNT)
	{
		file = open_part(directory, seed, part, "r");
		ok = (file && read_part(file, &split->parts[part], document_count));
		if (file && !ok)
			fprintf(stderr, "%s: bölünme dosyası veri setiyle uyuşmuyor\n",
				directory);
		if (file)
			fclose(file);
		part++;
	}
	if (!ok)
		split_free(split);
	return (ok);
}
