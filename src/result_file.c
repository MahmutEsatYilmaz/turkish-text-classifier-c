#include "result_file.h"
#include "io.h"
#include "project_paths.h"

#define PATH_SIZE 4096

/* results/<name><suffix> dosyasını açar; hata olursa mesaj yazar. */
FILE	*result_open(const char *name, const char *suffix)
{
	char	path[PATH_SIZE];
	FILE	*file;
	int		length;

	if (!io_make_directory(RESULTS_DIRECTORY))
		return (NULL);
	length = snprintf(path, sizeof(path), "%s/%s%s", RESULTS_DIRECTORY,
			name, suffix);
	if (length < 0 || (size_t)length >= sizeof(path))
	{
		fprintf(stderr, "%s: deney adı çok uzun\n", name);
		return (NULL);
	}
	file = fopen(path, "w");
	if (!file)
		perror(path);
	return (file);
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	result_close(FILE *file, const char *name)
{
	int	failed;

	failed = ferror(file);
	if (fclose(file) != 0 || failed)
	{
		fprintf(stderr, "%s: sonuç yazılamadı\n", name);
		return (0);
	}
	return (1);
}
