#ifndef SPLIT_H
# define SPLIT_H

# include "dataset.h"
# include <stdint.h>

typedef enum e_part
{
	PART_TRAIN,
	PART_VALIDATION,
	PART_TEST,
	PART_COUNT
}	t_part;

typedef struct s_index_list
{
	size_t	*items;
	size_t	count;
}	t_index_list;

/* Her parça, veri setindeki belge sıralarını tutar. */
typedef struct s_split
{
	t_index_list	parts[PART_COUNT];
}	t_split;

int		split_init(t_split *split, size_t capacity);
int		split_create(t_split *split, const t_dataset *dataset,
			const char *excluded, uint64_t seed);
size_t	split_count_class(const t_split *split, const t_dataset *dataset,
			t_part part, int label);
void	split_free(t_split *split);

#endif
