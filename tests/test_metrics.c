#include "metrics.h"
#include "report.h"
#include "report_file.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define SAMPLE_COUNT 10
#define BUF_SIZE 512

static int	close_to(double actual, double expected)
{
	return (fabs(actual - expected) < 0.000001);
}

/* Elle hesaplanan örnek. "c" hiç tahmin edilmez, kesinliği 0/0'dır: */
/*          a  b  c    kesinlik   duyarlılık   F1 */
/* a        3  1  0    3/6        3/4          0.6 */
/* b        2  2  0    2/4        2/4          0.5 */
/* c        1  1  0    0/0 = 0    0/2          0 */
/* Doğruluk 5/10, makro F1 (0.6 + 0.5 + 0) / 3. */
static void	fill_example(t_confusion *matrix)
{
	static const int	actual[] = {0, 0, 0, 0, 1, 1, 1, 1, 2, 2};
	static const int	predicted[] = {0, 0, 0, 1, 1, 1, 0, 0, 0, 1};
	int					i;

	assert(confusion_init(matrix, 3));
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		confusion_add(matrix, actual[i], predicted[i]);
		i++;
	}
}

static void	check_scores(const t_scores *scores, double precision,
		double recall, double f1)
{
	assert(close_to(scores->precision, precision));
	assert(close_to(scores->recall, recall));
	assert(close_to(scores->f1, f1));
}

/* Hiç belge yoksa bile sıfıra bölme olmamalıdır. */
static void	test_empty(void)
{
	t_confusion	matrix;
	t_metrics	metrics;

	assert(confusion_init(&matrix, 2));
	assert(metrics_compute(&metrics, &matrix));
	assert(metrics.accuracy == 0 && metrics.macro.f1 == 0);
	metrics_free(&metrics);
	confusion_free(&matrix);
}

static void	check_file(const char *path, const char *expected)
{
	char	content[BUF_SIZE];
	FILE	*file;
	size_t	size;

	file = fopen(path, "r");
	assert(file);
	size = fread(content, 1, sizeof(content) - 1, file);
	content[size] = '\0';
	fclose(file);
	assert(strcmp(content, expected) == 0);
}

/* Gerçek sonuçlara karışmasın diye dosyalar build/tests içinde yazılır. */
static void	test_files(const t_metrics *metrics, const t_confusion *matrix)
{
	char	*names[3];

	names[0] = "a";
	names[1] = "b";
	names[2] = "c";
	report_print(metrics, matrix, names);
	assert(chdir("build/tests") == 0);
	assert(report_save_metrics(metrics, names, "example"));
	assert(report_save_matrix(matrix, names, "example"));
	check_file("results/example.csv", "sinif,kesinlik,duyarlilik,f1,belge\n"
		"a,0.500000,0.750000,0.600000,4\nb,0.500000,0.500000,0.500000,4\n"
		"c,0.000000,0.000000,0.000000,2\n"
		"MAKRO,0.333333,0.416667,0.366667,10\nDOGRULUK,,,0.500000,10\n");
	check_file("results/example_matrix.csv",
		"gercek,a,b,c\na,3,1,0\nb,2,2,0\nc,1,1,0\n");
}

int	main(void)
{
	t_confusion	matrix;
	t_metrics	metrics;

	test_empty();
	fill_example(&matrix);
	assert(metrics_compute(&metrics, &matrix));
	assert(close_to(metrics.accuracy, 0.5));
	check_scores(&metrics.classes[0], 0.5, 0.75, 0.6);
	check_scores(&metrics.classes[1], 0.5, 0.5, 0.5);
	check_scores(&metrics.classes[2], 0, 0, 0);
	check_scores(&metrics.macro, 1.0 / 3, 1.25 / 3, 1.1 / 3);
	test_files(&metrics, &matrix);
	metrics_free(&metrics);
	confusion_free(&matrix);
	printf("test_metrics: tamam\n");
	return (0);
}
