#include "evaluation.h"
#include "metrics.h"
#include "report.h"
#include "report_file.h"
#include "result_file.h"
#include "timer.h"

/* Ölçütleri hesaplar, tabloları yazdırır ve results/'a kaydeder. */
static int	report(const t_evaluation *evaluation, const t_confusion *matrix)
{
	t_metrics	metrics;
	int			ok;

	if (!metrics_compute(&metrics, matrix))
		return (0);
	printf("%s (%s)\n", evaluation->name, evaluation->title);
	report_print(&metrics, matrix, evaluation->class_names);
	ok = report_save_metrics(&metrics, evaluation->class_names,
			evaluation->name)
		&& report_save_matrix(matrix, evaluation->class_names,
			evaluation->name);
	metrics_free(&metrics);
	return (ok);
}

/* Modeli ölçer, tabloyu ve tahmin süresini yazdırır, results/'a kaydeder. */
int	evaluation_report(const t_evaluation *evaluation, t_predict predict,
		const void *model)
{
	t_confusion	matrix;
	double		start;
	double		elapsed;
	int			ok;

	matrix.class_count = evaluation->class_count;
	start = timer_now();
	if (!evaluate(&matrix, evaluation->features, predict, model))
		return (0);
	elapsed = timer_now() - start;
	ok = report(evaluation, &matrix);
	printf("Tahmin süresi: %.6f sn\n", elapsed);
	confusion_free(&matrix);
	return (ok);
}

/* results/<name>_predictions.csv: her belgenin gerçek ve tahmin edilen */
/* sınıfı. sira, bölünme dosyasındaki belge sırasıdır (0'dan başlar). */
int	evaluation_save_predictions(const t_evaluation *evaluation,
		t_predict predict, const void *model)
{
	const t_features	*features;
	FILE				*file;
	size_t				i;

	file = result_open(evaluation->name, "_predictions.csv");
	if (!file)
		return (0);
	features = evaluation->features;
	fprintf(file, "sira,gercek,tahmin\n");
	i = 0;
	while (i < features->count)
	{
		fprintf(file, "%zu,%s,%s\n", i,
			evaluation->class_names[features->labels[i]],
			evaluation->class_names[predict(model, &features->rows[i])]);
		i++;
	}
	return (result_close(file, evaluation->name));
}
