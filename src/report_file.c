#include "report_file.h"
#include "io.h"
#include "project_paths.h"
#include <stdio.h>

#define PATH_SIZE 4096

/* results/<name><suffix> dosyasını açar; hata olursa mesaj yazar. */
static FILE	*open_result(const char *name, const char *suffix)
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
static int	close_result(FILE *file, const char *name)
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

/* results/<name>.csv: sınıf başına ölçütler, makro ortalama ve doğruluk. */
int	report_save_metrics(const t_metrics *metrics, char **class_names,
		const char *name)
{
	const t_scores	*scores;
	FILE			*file;
	int				label;

	file = open_result(name, ".csv");
	if (!file)
		return (0);
	fprintf(file, "sinif,kesinlik,duyarlilik,f1,belge\n");
	label = 0;
	while (label < metrics->class_count)
	{
		scores = &metrics->classes[label];
		fprintf(file, "%s,%.6f,%.6f,%.6f,%zu\n", class_names[label++],
			scores->precision, scores->recall, scores->f1, scores->support);
	}
	scores = &metrics->macro;
	fprintf(file, "MAKRO,%.6f,%.6f,%.6f,%zu\n", scores->precision,
		scores->recall, scores->f1, scores->support);
	fprintf(file, "DOGRULUK,,,%.6f,%zu\n", metrics->accuracy, scores->support);
	return (close_result(file, name));
}

/* results/<name>_matrix.csv: scripts/confusion_matrix.gp ile çizilir. */
int	report_save_matrix(const t_confusion *matrix, char **class_names,
		const char *name)
{
	FILE	*file;
	int		actual;
	int		predicted;

	file = open_result(name, "_matrix.csv");
	if (!file)
		return (0);
	fprintf(file, "gercek");
	predicted = 0;
	while (predicted < matrix->class_count)
		fprintf(file, ",%s", class_names[predicted++]);
	fprintf(file, "\n");
	actual = 0;
	while (actual < matrix->class_count)
	{
		fprintf(file, "%s", class_names[actual]);
		predicted = 0;
		while (predicted < matrix->class_count)
			fprintf(file, ",%zu", confusion_get(matrix, actual, predicted++));
		fprintf(file, "\n");
		actual++;
	}
	return (close_result(file, name));
}
