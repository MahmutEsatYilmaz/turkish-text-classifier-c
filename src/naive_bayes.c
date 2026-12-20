#include "naive_bayes.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Sıfırlanmış tablolar açar; bellek yetmezse 0 döner. */
int	naive_bayes_init(t_naive_bayes *model, int class_count, size_t dimension)
{
	model->class_count = class_count;
	model->dimension = dimension;
	model->log_prior = calloc(class_count, sizeof(double));
	model->log_likelihood = calloc((size_t)class_count * dimension + 1,
			sizeof(double));
	if (model->log_prior && model->log_likelihood)
		return (1);
	naive_bayes_free(model);
	return (0);
}

/* Her sınıfın belge sayısını ve kelime sayılarının toplamını biriktirir. */
/* Sayılar önce log_prior ve log_likelihood tablolarına yazılır. */
static void	accumulate(t_naive_bayes *model, const t_features *train)
{
	const t_sparse	*row;
	double			*counts;
	size_t			i;
	size_t			j;

	i = 0;
	while (i < train->count)
	{
		row = &train->rows[i];
		model->log_prior[train->labels[i]] += 1;
		counts = model->log_likelihood + train->labels[i] * model->dimension;
		j = 0;
		while (j < row->count)
		{
			counts[row->indices[j]] += row->values[j];
			j++;
		}
		i++;
	}
}

/* P(t | c) = (c'de t'nin toplamı + alpha) / (c'nin toplamı + alpha * V). */
/* alpha (Laplace yumuşatma), sınıfta hiç geçmeyen kelimenin olasılığını */
/* 0 yapmaz. Olasılıklar küçük olduğu için log'ları tutulur. */
static void	to_log_likelihood(t_naive_bayes *model, int label, double alpha)
{
	double	*counts;
	double	total;
	size_t	t;

	counts = model->log_likelihood + label * model->dimension;
	total = 0;
	t = 0;
	while (t < model->dimension)
		total += counts[t++];
	t = 0;
	while (t < model->dimension)
	{
		counts[t] = log((counts[t] + alpha)
				/ (total + alpha * model->dimension));
		t++;
	}
}

/* Multinomial Naive Bayes. Satırlar kelime sayıları ya da TF-IDF olabilir. */
/* Bellek yetmezse 0 döner. */
int	naive_bayes_train(t_naive_bayes *model, const t_features *train,
		int class_count, double alpha)
{
	int	label;

	if (!naive_bayes_init(model, class_count, train->dimension))
		return (0);
	accumulate(model, train);
	label = 0;
	while (label < class_count)
	{
		model->log_prior[label] = log(model->log_prior[label] / train->count);
		to_log_likelihood(model, label, alpha);
		label++;
	}
	return (1);
}

/* toplam(sayı(t) * log P(t | c)): belgenin bu sınıftan gelme log olasılığı */
/* (sabit terim hariç). */
static double	score_words(const double *log_likelihood, const t_sparse *row)
{
	double	score;
	size_t	i;

	score = 0;
	i = 0;
	while (i < row->count)
	{
		score += row->values[i] * log_likelihood[row->indices[i]];
		i++;
	}
	return (score);
}

/* argmax_c [log P(c) + toplam(sayı(t) * log P(t | c))]. Eşitlikte küçük */
/* etiket seçilir. */
int	naive_bayes_predict(const void *model, const t_sparse *row)
{
	const t_naive_bayes	*nb;
	double				score;
	double				best_score;
	int					best;
	int					label;

	nb = model;
	best = 0;
	best_score = -INFINITY;
	label = 0;
	while (label < nb->class_count)
	{
		score = nb->log_prior[label] + score_words(nb->log_likelihood
				+ label * nb->dimension, row);
		if (score > best_score)
		{
			best_score = score;
			best = label;
		}
		label++;
	}
	return (best);
}

/* Olasılık tablolarını serbest bırakır. */
void	naive_bayes_free(t_naive_bayes *model)
{
	free(model->log_prior);
	free(model->log_likelihood);
	memset(model, 0, sizeof(*model));
}
