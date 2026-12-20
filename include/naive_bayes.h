#ifndef NAIVE_BAYES_H
# define NAIVE_BAYES_H

# include "feature_set.h"

/* log_likelihood[c * dimension + t] = log P(t | c). */
typedef struct s_naive_bayes
{
	int		class_count;
	size_t	dimension;
	double	*log_prior;
	double	*log_likelihood;
}	t_naive_bayes;

int		naive_bayes_init(t_naive_bayes *model, int class_count,
			size_t dimension);
int		naive_bayes_train(t_naive_bayes *model, const t_features *train,
			int class_count, double alpha);
int		naive_bayes_predict(const void *model, const t_sparse *row);
void	naive_bayes_free(t_naive_bayes *model);
int		naive_bayes_save(const t_naive_bayes *model, const char *path);
int		naive_bayes_load(t_naive_bayes *model, const char *path);

#endif
