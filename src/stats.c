#include "stats.h"
#include "text.h"
#include <stdio.h>

/* Tablonun bir satırı: ad, belge sayısı, ortalama kelime. */
static void	print_row(const char *name, size_t docs, size_t words)
{
	double	average;

	average = 0;
	if (docs > 0)
		average = (double)words / docs;
	printf("%-16s %8zu %12.1f\n", name, docs, average);
}

/* Sınıfın satırını yazdırır ve toplam kelime sayısını döndürür. */
static size_t	print_class(const t_dataset *dataset, int label)
{
	size_t	i;
	size_t	docs;
	size_t	words;

	docs = 0;
	words = 0;
	i = 0;
	while (i < dataset->count)
	{
		if (dataset->docs[i].label == label)
		{
			docs++;
			words += text_count_words(dataset->docs[i].text);
		}
		i++;
	}
	print_row(dataset->class_names[label], docs, words);
	return (words);
}

/* Sınıf başına belge sayısı ve ortalama kelime tablosunu yazdırır. */
void	stats_print(const t_dataset *dataset)
{
	size_t	words;
	int		label;

	printf("SINIF               BELGE  ORT. KELIME\n");
	words = 0;
	label = 0;
	while (label < dataset->class_count)
		words += print_class(dataset, label++);
	print_row("TOPLAM", dataset->count, words);
	printf("Atlanan (bozuk UTF-8): %zu\n", dataset->skipped);
}
