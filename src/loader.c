#include "loader.h"
#include "io.h"
#include "text.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* Gizli girdileri ("." ve ".." dahil) eler. */
static int	is_visible(const struct dirent *entry)
{
	return (entry->d_name[0] != '.');
}

/* Yalnızca .txt dosyalarını seçer. */
static int	is_text_file(const struct dirent *entry)
{
	const char	*extension;

	extension = strrchr(entry->d_name, '.');
	return (is_visible(entry) && extension && strcmp(extension, ".txt") == 0);
}

/* Bozuk belge atlanır ve sayılır (hata değildir). Hata olursa 0 döner. */
static int	load_document(t_dataset *dataset, const char *directory,
		const char *name, int label)
{
	char	*path;
	char	*text;
	size_t	size;

	path = io_join_path(directory, name);
	if (!path)
		return (0);
	text = io_read_file(path, &size);
	free(path);
	if (!text)
		return (0);
	if (!text_is_valid_utf8(text, size))
	{
		fprintf(stderr, "%s/%s: bozuk UTF-8, atlandı\n", directory, name);
		dataset->skipped++;
		free(text);
		return (1);
	}
	text_strip_bom(text);
	if (!dataset_add_document(dataset, text, label))
	{
		free(text);
		return (0);
	}
	return (1);
}

/* Klasördeki .txt dosyalarını, klasörün adını taşıyan sınıfa ekler. */
static int	load_class(t_dataset *dataset, const char *path, const char *name)
{
	struct dirent	**entries;
	int				count;
	int				i;
	int				label;
	int				ok;

	count = scandir(path, &entries, is_text_file, alphasort);
	if (count < 0)
	{
		perror(path);
		return (0);
	}
	label = dataset_add_class(dataset, name);
	ok = (label >= 0);
	i = 0;
	while (i < count)
	{
		ok = ok && load_document(dataset, path, entries[i]->d_name, label);
		free(entries[i++]);
	}
	free(entries);
	return (ok);
}

/* Sınıf klasörü olmayan dosyalar yok sayılır. */
static int	load_entry(t_dataset *dataset, const char *root, const char *name)
{
	struct stat	info;
	char		*path;
	int			ok;

	path = io_join_path(root, name);
	if (!path)
		return (0);
	ok = 1;
	if (stat(path, &info) != 0)
	{
		perror(path);
		ok = 0;
	}
	else if (S_ISDIR(info.st_mode))
		ok = load_class(dataset, path, name);
	free(path);
	return (ok);
}

/* root altındaki her klasörü bir sınıf olarak okur. Sıra dosya adlarına */
/* göre sabittir. Hata olursa 0 döner ve veri seti boşaltılır. */
int	load_dataset(t_dataset *dataset, const char *root)
{
	struct dirent	**entries;
	int				count;
	int				i;
	int				ok;

	dataset_init(dataset);
	count = scandir(root, &entries, is_visible, alphasort);
	if (count < 0)
	{
		perror(root);
		return (0);
	}
	ok = 1;
	i = 0;
	while (i < count)
	{
		ok = ok && load_entry(dataset, root, entries[i]->d_name);
		free(entries[i++]);
	}
	free(entries);
	if (ok && dataset->count == 0)
		fprintf(stderr, "%s: belge bulunamadı\n", root);
	ok = ok && dataset->count > 0;
	if (!ok)
		dataset_free(dataset);
	return (ok);
}
