#include "class_names.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Her satıra bir sınıf adı yazar; satır numarası etiketidir (0'dan). */
int	class_names_save(char **names, int count, const char *path)
{
	FILE	*file;
	int		failed;
	int		i;

	file = fopen(path, "w");
	if (!file)
	{
		perror(path);
		return (0);
	}
	i = 0;
	while (i < count)
		fprintf(file, "%s\n", names[i++]);
	failed = ferror(file);
	if (fclose(file) != 0 || failed)
	{
		fprintf(stderr, "%s: yazılamadı\n", path);
		return (0);
	}
	return (1);
}

/* Satırları ayırır ve sayar; names NULL ise yalnızca sayar. */
static int	split_lines(char *content, char **names)
{
	char	*line;
	char	*rest;
	int		count;

	count = 0;
	line = strtok_r(content, "\n", &rest);
	while (line)
	{
		if (names)
			names[count] = line;
		count++;
		line = strtok_r(NULL, "\n", &rest);
	}
	return (count);
}

/* Adları kopyalar ki dosya içeriği serbest bırakılabilsin. */
static char	**copy_names(char **lines, int count)
{
	char	**names;
	int		i;

	names = calloc(count + 1, sizeof(*names));
	i = 0;
	while (names && i < count)
	{
		names[i] = strdup(lines[i]);
		if (!names[i])
		{
			class_names_free(names, i);
			return (NULL);
		}
		i++;
	}
	return (names);
}

/* Hata olursa veya dosya boşsa mesaj yazar ve NULL döner. */
char	**class_names_load(const char *path, int *count)
{
	char	**lines;
	char	**names;
	char	*content;
	char	*copy;
	size_t	size;

	content = io_read_file(path, &size);
	if (!content)
		return (NULL);
	copy = strdup(content);
	*count = 0;
	if (copy)
		*count = split_lines(copy, NULL);
	free(copy);
	lines = calloc(*count + 1, sizeof(*lines));
	names = NULL;
	if (lines && *count > 0 && split_lines(content, lines) == *count)
		names = copy_names(lines, *count);
	if (!names)
		fprintf(stderr, "%s: sınıf adları okunamadı\n", path);
	free(lines);
	free(content);
	return (names);
}

/* names NULL olabilir. */
void	class_names_free(char **names, int count)
{
	int	i;

	i = 0;
	while (names && i < count)
		free(names[i++]);
	free(names);
}
