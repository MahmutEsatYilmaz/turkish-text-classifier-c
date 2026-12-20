#include "experiment.h"
#include "evaluation.h"
#include <stdio.h>
#include <stdlib.h>

/* Eğitimde en kalabalık sınıfın etiketi. */
static int	find_majority(const t_experiment *experiment)
{
	size_t	*counts;
	int		label;
	int		best;
	size_t	i;

	counts = calloc(experiment->class_count, sizeof(*counts));
	if (!counts)
		return (0);
	i = 0;
	while (i < experiment->train.count)
	{
		counts[experiment->train.labels[i]]++;
		i++;
	}
	best = 0;
	label = 1;
	while (label < experiment->class_count)
	{
		if (counts[label] > counts[best])
			best = label;
		label++;
	}
	free(counts);
	return (best);
}

/* Bir modelin geçmesi gereken iki çizgi: rastgele tahmin ve hep en */
/* kalabalık sınıfı söyleyen model. */
void	experiment_print_baselines(const t_experiment *experiment)
{
	const t_features	*validation;
	size_t				hits;
	size_t				i;
	int					majority;
	double				share;

	validation = &experiment->validation;
	majority = find_majority(experiment);
	hits = 0;
	i = 0;
	while (i < validation->count)
		hits += (validation->labels[i++] == majority);
	share = 0;
	if (validation->count > 0)
		share = (double)hits / validation->count;
	printf("Rastgele tahmin:        doğruluk %.4f\n",
		1.0 / experiment->class_count);
	printf("Hep \"%s\" diyen model: doğruluk %.4f, makro F1 %.4f\n\n",
		experiment->class_names[majority], share,
		2 * share / (1 + share) / experiment->class_count);
}

/* Modeli doğrulama verisinde ölçer. */
int	experiment_report(const t_experiment *experiment, t_predict predict,
		const void *model)
{
	t_evaluation	evaluation;

	evaluation.name = experiment->name;
	evaluation.title = "doğrulama verisi";
	evaluation.class_names = experiment->class_names;
	evaluation.class_count = experiment->class_count;
	evaluation.features = &experiment->validation;
	return (evaluation_report(&evaluation, predict, model));
}
