#include "split.h"
#include "rng.h"
#include <stdlib.h>
#include <string.h>

#define TRAIN_PERCENT 70
#define VALIDATION_PERCENT 15

/* Her parçaya capacity kadar yer açar; bellek yetmezse 0 döner. */
int	split_init(t_split *split, size_t capacity)
{
	int	part;

	memset(split, 0, sizeof(*split));
	part = 0;
	while (part < PART_COUNT)
	{
		split->parts[part].items = malloc(capacity * sizeof(size_t));
		if (!split->parts[part].items)
		{
			split_free(split);
			return (0);
		}
		part++;
	}
	return (1);
}

/* Sınıfın çıkarılmamış belgelerini indices'e yazar, sayısını döndürür. */
static size_t	collect_class(const t_dataset *dataset, const char *excluded,
		int label, size_t *indices)
{
	size_t	i;
	size_t	count;

	count = 0;
	i = 0;
	while (i < dataset->count)
	{
		if (dataset->docs[i].label == label && !excluded[i])
			indices[count++] = i;
		i++;
	}
	return (count);
}

/* Karıştırılmış belgeleri sırayla eğitim, doğrulama ve teste dağıtır. */
static void	distribute(t_split *split, const size_t *indices, size_t count)
{
	t_index_list	*list;
	size_t			train_end;
	size_t			validation_end;
	size_t			i;

	train_end = count * TRAIN_PERCENT / 100;
	validation_end = train_end + count * VALIDATION_PERCENT / 100;
	i = 0;
	while (i < count)
	{
		list = &split->parts[PART_TEST];
		if (i < train_end)
			list = &split->parts[PART_TRAIN];
		else if (i < validation_end)
			list = &split->parts[PART_VALIDATION];
		list->items[list->count++] = indices[i++];
	}
}

/* Katmanlı bölme: her sınıf ayrı karıştırılıp bölünür, böylece sınıf */
/* oranları üç parçada da aynı kalır. Bellek yetmezse 0 döner. */
int	split_create(t_split *split, const t_dataset *dataset,
		const char *excluded, uint64_t seed)
{
	t_rng	rng;
	size_t	*indices;
	size_t	count;
	int		label;

	indices = malloc(dataset->count * sizeof(*indices));
	if (!indices || !split_init(split, dataset->count))
	{
		free(indices);
		return (0);
	}
	rng_init(&rng, seed);
	label = 0;
	while (label < dataset->class_count)
	{
		count = collect_class(dataset, excluded, label, indices);
		rng_shuffle(&rng, indices, count);
		distribute(split, indices, count);
		label++;
	}
	free(indices);
	return (1);
}

/* Parçada bu sınıftan kaç belge olduğunu döndürür. */
size_t	split_count_class(const t_split *split, const t_dataset *dataset,
		t_part part, int label)
{
	const t_index_list	*list;
	size_t				count;
	size_t				i;

	list = &split->parts[part];
	count = 0;
	i = 0;
	while (i < list->count)
		count += (dataset->docs[list->items[i++]].label == label);
	return (count);
}

/* Üç parçanın listelerini serbest bırakır. */
void	split_free(t_split *split)
{
	int	part;

	part = 0;
	while (part < PART_COUNT)
		free(split->parts[part++].items);
	memset(split, 0, sizeof(*split));
}
