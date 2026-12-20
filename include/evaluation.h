#ifndef EVALUATION_H
# define EVALUATION_H

# include "evaluate.h"

/* Bir modelin hangi veriyle ölçüleceği. name sonuç dosyalarının adıdır, */
/* title ekranda görünür (ör. "doğrulama verisi"). */
typedef struct s_evaluation
{
	const char			*name;
	const char			*title;
	char				**class_names;
	int					class_count;
	const t_features	*features;
}	t_evaluation;

int	evaluation_report(const t_evaluation *evaluation, t_predict predict,
		const void *model);
int	evaluation_save_predictions(const t_evaluation *evaluation,
		t_predict predict, const void *model);

#endif
