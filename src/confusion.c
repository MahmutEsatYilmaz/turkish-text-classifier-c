#include "confusion.h"
#include <stdlib.h>

/* Sıfırlarla dolu matris açar; bellek yetmezse 0 döner. */
int	confusion_init(t_confusion *matrix, int class_count)
{
	matrix->class_count = class_count;
	matrix->cells = calloc((size_t)class_count * class_count,
			sizeof(*matrix->cells));
	return (matrix->cells != NULL);
}

/* Gerçek ve tahmin edilen sınıfın tek boyutlu dizideki yeri. */
static size_t	get_position(const t_confusion *matrix, int actual,
		int predicted)
{
	return ((size_t)actual * matrix->class_count + predicted);
}

/* Bir belgenin sonucunu ekler. */
void	confusion_add(t_confusion *matrix, int actual, int predicted)
{
	matrix->cells[get_position(matrix, actual, predicted)]++;
}

/* Gerçeği actual olup predicted diye tahmin edilen belge sayısı. */
size_t	confusion_get(const t_confusion *matrix, int actual, int predicted)
{
	return (matrix->cells[get_position(matrix, actual, predicted)]);
}

/* Sayı tablosunu serbest bırakır. */
void	confusion_free(t_confusion *matrix)
{
	free(matrix->cells);
	matrix->cells = NULL;
}
