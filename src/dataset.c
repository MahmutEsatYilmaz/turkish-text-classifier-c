#include "dataset.h"
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 256

/* Boş veri seti; her zaman dataset_free ile boşaltılabilir. */
void	dataset_init(t_dataset *dataset)
{
	memset(dataset, 0, sizeof(*dataset));
}

/* Yeni sınıfın etiketini döndürür, bellek yetmezse -1. */
int	dataset_add_class(t_dataset *dataset, const char *name)
{
	char	**names;
	char	*copy;

	copy = strdup(name);
	if (!copy)
		return (-1);
	names = realloc(dataset->class_names,
			(dataset->class_count + 1) * sizeof(*names));
	if (!names)
	{
		free(copy);
		return (-1);
	}
	dataset->class_names = names;
	names[dataset->class_count] = copy;
	dataset->class_count++;
	return (dataset->class_count - 1);
}

/* Başarılıysa 1 döner ve text artık veri setine aittir; yoksa 0 döner. */
int	dataset_add_document(t_dataset *dataset, char *text, int label)
{
	t_document	*docs;
	size_t		capacity;

	if (dataset->count == dataset->capacity)
	{
		capacity = dataset->capacity * 2;
		if (capacity == 0)
			capacity = INITIAL_CAPACITY;
		docs = realloc(dataset->docs, capacity * sizeof(*docs));
		if (!docs)
			return (0);
		dataset->docs = docs;
		dataset->capacity = capacity;
	}
	dataset->docs[dataset->count].text = text;
	dataset->docs[dataset->count].label = label;
	dataset->count++;
	return (1);
}

/* Metinleri ve sınıf adlarını da serbest bırakır. */
void	dataset_free(t_dataset *dataset)
{
	size_t	i;
	int		label;

	i = 0;
	while (i < dataset->count)
		free(dataset->docs[i++].text);
	label = 0;
	while (label < dataset->class_count)
		free(dataset->class_names[label++]);
	free(dataset->docs);
	free(dataset->class_names);
	dataset_init(dataset);
}
