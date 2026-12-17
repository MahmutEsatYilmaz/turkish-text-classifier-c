#ifndef METRICS_H
# define METRICS_H

# include "confusion.h"

/* support: bu sınıftaki gerçek belge sayısı. */
typedef struct s_scores
{
	double	precision;
	double	recall;
	double	f1;
	size_t	support;
}	t_scores;

/* macro: sınıf puanlarının ortalaması; her sınıf eşit ağırlıktadır. */
typedef struct s_metrics
{
	double		accuracy;
	t_scores	macro;
	t_scores	*classes;
	int			class_count;
}	t_metrics;

int		metrics_compute(t_metrics *metrics, const t_confusion *matrix);
void	metrics_free(t_metrics *metrics);

#endif
