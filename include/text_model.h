#ifndef TEXT_MODEL_H
# define TEXT_MODEL_H

# include "mlp.h"
# include "vectorizer.h"

/* Ham metinden sınıfa giden yolun tamamı: ön işleme, sözlük ve IDF, ağ ve */
/* sınıf adları. Hepsi aynı eğitimden gelmelidir. */
typedef struct s_text_model
{
	t_vectorizer	vectorizer;
	t_mlp			mlp;
	char			**class_names;
	int				class_count;
}	t_text_model;

const double	*text_model_classify(t_text_model *model, const char *text,
					size_t *known_words);
void			text_model_free(t_text_model *model);

#endif
