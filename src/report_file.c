#include "report_file.h"
#include "result_file.h"

/* results/<name>.csv: sınıf başına ölçütler, makro ortalama ve doğruluk. */
int	report_save_metrics(const t_metrics *metrics, char **class_names,
		const char *name)
{
	const t_scores	*scores;
	FILE			*file;
	int				label;

	file = result_open(name, ".csv");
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
	return (result_close(file, name));
}

/* results/<name>_matrix.csv: scripts/confusion_matrix.gp ile çizilir. */
int	report_save_matrix(const t_confusion *matrix, char **class_names,
		const char *name)
{
	FILE	*file;
	int		actual;
	int		predicted;

	file = result_open(name, "_matrix.csv");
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
	return (result_close(file, name));
}
