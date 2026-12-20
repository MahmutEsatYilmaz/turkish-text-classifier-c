#ifndef EXPERIMENT_H
# define EXPERIMENT_H

# include "evaluate.h"
# include "feature_set.h"

# define EXPERIMENT_NAME_SIZE 128

/* Bir modelin eğitim ve doğrulama verisi. Test verisi burada yoktur: */
/* modeller ayarlanırken teste bakılmaz. */
typedef struct s_experiment
{
	char		name[EXPERIMENT_NAME_SIZE];
	char		**class_names;
	int			class_count;
	t_features	train;
	t_features	validation;
}	t_experiment;

int		experiment_load(t_experiment *experiment, int use_tfidf);
void	experiment_print_baselines(const t_experiment *experiment);
int		experiment_report(const t_experiment *experiment, t_predict predict,
			const void *model);
void	experiment_free(t_experiment *experiment);

#endif
