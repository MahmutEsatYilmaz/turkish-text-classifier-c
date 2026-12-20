#ifndef EVALUATE_H
# define EVALUATE_H

# include "confusion.h"
# include "feature_set.h"

/* Her model bu biçimde bir tahmin fonksiyonu verir; böylece hepsi aynı */
/* kodla ölçülür. */
typedef int	(*t_predict)(const void *model, const t_sparse *row);

int	evaluate(t_confusion *matrix, const t_features *features,
		t_predict predict, const void *model);

#endif
