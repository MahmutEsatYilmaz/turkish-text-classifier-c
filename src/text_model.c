#include "text_model.h"
#include "class_names.h"
#include "tfidf.h"

/* Metni eğitimdekiyle aynı adımlardan geçirir ve sınıf olasılıklarını */
/* döndürür; sonuç modelin içindedir. known_words: metinde sözlükten kaç */
/* farklı kelime olduğu. Bellek yetmezse NULL döner. */
const double	*text_model_classify(t_text_model *model, const char *text,
		size_t *known_words)
{
	t_sparse		row;
	const double	*probabilities;

	if (!vectorizer_count_text(&model->vectorizer, text, &row))
		return (NULL);
	tfidf_apply(&model->vectorizer.vocab, &row);
	*known_words = row.count;
	probabilities = mlp_forward(&model->mlp, &row);
	sparse_free(&row);
	return (probabilities);
}

/* text_model_load ile yüklenen modelin belleğini bırakır. */
void	text_model_free(t_text_model *model)
{
	vectorizer_free(&model->vectorizer);
	mlp_free(&model->mlp);
	class_names_free(model->class_names, model->class_count);
	model->class_names = NULL;
	model->class_count = 0;
}
