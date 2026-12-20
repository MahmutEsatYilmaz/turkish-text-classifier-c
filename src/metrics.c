#include "metrics.h"
#include <stdlib.h>
#include <string.h>

/* Payda 0 ise 0 döner: hiç tahmin edilmeyen sınıfın kesinliği 0 sayılır. */
static double	divide(double numerator, double denominator)
{
	if (denominator == 0)
		return (0);
	return (numerator / denominator);
}

/* Kesinlik: "c" denenlerin kaçı gerçekten c. Duyarlılık: gerçek c'lerin */
/* kaçı bulundu. F1: ikisinin harmonik ortalaması. */
static t_scores	score_class(const t_confusion *matrix, int label)
{
	t_scores	scores;
	size_t		predicted;
	size_t		correct;
	int			other;

	predicted = 0;
	scores.support = 0;
	other = 0;
	while (other < matrix->class_count)
	{
		predicted += confusion_get(matrix, other, label);
		scores.support += confusion_get(matrix, label, other);
		other++;
	}
	correct = confusion_get(matrix, label, label);
	scores.precision = divide(correct, predicted);
	scores.recall = divide(correct, scores.support);
	scores.f1 = divide(2 * scores.precision * scores.recall,
			scores.precision + scores.recall);
	return (scores);
}

/* Bütün ölçütleri karışıklık matrisinden hesaplar; bellek yetmezse 0. */
int	metrics_compute(t_metrics *metrics, const t_confusion *matrix)
{
	t_scores	*scores;
	size_t		correct;
	int			label;

	memset(metrics, 0, sizeof(*metrics));
	metrics->class_count = matrix->class_count;
	metrics->classes = malloc(matrix->class_count * sizeof(*scores));
	if (!metrics->classes)
		return (0);
	correct = 0;
	label = 0;
	while (label < matrix->class_count)
	{
		scores = &metrics->classes[label];
		*scores = score_class(matrix, label);
		metrics->macro.precision += scores->precision / matrix->class_count;
		metrics->macro.recall += scores->recall / matrix->class_count;
		metrics->macro.f1 += scores->f1 / matrix->class_count;
		metrics->macro.support += scores->support;
		correct += confusion_get(matrix, label, label);
		label++;
	}
	metrics->accuracy = divide(correct, metrics->macro.support);
	return (1);
}

/* Sınıf başına ölçütleri serbest bırakır. */
void	metrics_free(t_metrics *metrics)
{
	free(metrics->classes);
	metrics->classes = NULL;
}
