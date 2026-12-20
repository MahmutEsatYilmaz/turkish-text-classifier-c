#include "report.h"
#include <stdio.h>

/* Karışıklık matrisi: satır gerçek, sütun tahmin edilen sınıf. */
static void	print_matrix(const t_confusion *matrix, char **class_names)
{
	int	actual;
	int	predicted;

	printf("\nSatır: gerçek sınıf, sütun: tahmin\n%-12s", "");
	predicted = 0;
	while (predicted < matrix->class_count)
		printf(" %11.11s", class_names[predicted++]);
	printf("\n");
	actual = 0;
	while (actual < matrix->class_count)
	{
		printf("%-12.12s", class_names[actual]);
		predicted = 0;
		while (predicted < matrix->class_count)
			printf(" %11zu", confusion_get(matrix, actual, predicted++));
		printf("\n");
		actual++;
	}
}

/* Bir satır: kesinlik, duyarlılık ve F1. */
static void	print_scores(const char *name, const t_scores *scores)
{
	printf("%-12.12s %9.4f %11.4f %8.4f %6zu\n", name, scores->precision,
		scores->recall, scores->f1, scores->support);
}

/* Ölçütleri ve karışıklık matrisini tablo olarak yazdırır. */
void	report_print(const t_metrics *metrics, const t_confusion *matrix,
		char **class_names)
{
	int	label;

	printf("SINIF         KESINLIK  DUYARLILIK       F1  BELGE\n");
	label = 0;
	while (label < metrics->class_count)
	{
		print_scores(class_names[label], &metrics->classes[label]);
		label++;
	}
	print_scores("MAKRO", &metrics->macro);
	printf("Doğruluk: %.4f\n", metrics->accuracy);
	print_matrix(matrix, class_names);
}
