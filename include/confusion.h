#ifndef CONFUSION_H
# define CONFUSION_H

# include <stddef.h>

/* Karışıklık matrisi: satır gerçek sınıf, sütun tahmin edilen sınıftır. */
typedef struct s_confusion
{
	size_t	*cells;
	int		class_count;
}	t_confusion;

int		confusion_init(t_confusion *matrix, int class_count);
void	confusion_add(t_confusion *matrix, int actual, int predicted);
size_t	confusion_get(const t_confusion *matrix, int actual, int predicted);
void	confusion_free(t_confusion *matrix);

#endif
