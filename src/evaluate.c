#include "evaluate.h"

/* Her belgeyi tahmin edip matrise ekler; bellek yetmezse 0 döner. */
int	evaluate(t_confusion *matrix, const t_features *features,
		t_predict predict, const void *model)
{
	int		class_count;
	size_t	i;

	class_count = matrix->class_count;
	if (!confusion_init(matrix, class_count))
		return (0);
	i = 0;
	while (i < features->count)
	{
		confusion_add(matrix, features->labels[i],
			predict(model, &features->rows[i]));
		i++;
	}
	return (1);
}
