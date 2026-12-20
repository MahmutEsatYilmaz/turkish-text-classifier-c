#ifndef DATASET_H
# define DATASET_H

# include <stddef.h>

typedef struct s_document
{
	char	*text;
	int		label;
}	t_document;

/* label, class_names dizisindeki sıradır. skipped: bozuk UTF-8 yüzünden */
/* atlanan belge sayısı. */
typedef struct s_dataset
{
	t_document	*docs;
	size_t		count;
	size_t		capacity;
	char		**class_names;
	int			class_count;
	size_t		skipped;
}	t_dataset;

void	dataset_init(t_dataset *dataset);
int		dataset_add_class(t_dataset *dataset, const char *name);
int		dataset_add_document(t_dataset *dataset, char *text, int label);
void	dataset_free(t_dataset *dataset);

#endif
