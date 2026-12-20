#include "vectorizer.h"
#include "tfidf.h"
#include "vocab_select.h"

/* Hata olursa 0 döner. */
int	vectorizer_init(t_vectorizer *vectorizer,
		const t_vectorizer_options *options)
{
	vectorizer->options = *options;
	vocab_init(&vectorizer->vocab);
	return (preprocessor_init(&vectorizer->preprocessor,
			&options->preprocess));
}

/* Sözlüğü ve IDF'yi öğrenir. Veri sızıntısı olmasın diye yalnızca eğitim */
/* belgeleri verilmelidir. Hata olursa 0 döner. */
int	vectorizer_fit(t_vectorizer *vectorizer, const t_dataset *dataset,
		const t_index_list *train)
{
	t_tokens	tokens;
	size_t		i;
	int			ok;

	i = 0;
	while (i < train->count)
	{
		if (!preprocessor_run(&vectorizer->preprocessor,
				dataset->docs[train->items[i]].text, &tokens))
			return (0);
		ok = vocab_add_document(&vectorizer->vocab, &tokens);
		tokens_free(&tokens);
		if (!ok)
			return (0);
		i++;
	}
	return (vocab_select(&vectorizer->vocab, vectorizer->options.max_words,
			vectorizer->options.min_documents));
}

/* Bir metni kelime sayısı vektörüne çevirir. Hata olursa 0 döner. */
int	vectorizer_count_text(t_vectorizer *vectorizer, const char *text,
		t_sparse *row)
{
	t_tokens	tokens;
	int			ok;

	if (!preprocessor_run(&vectorizer->preprocessor, text, &tokens))
		return (0);
	ok = tfidf_count_words(&vectorizer->vocab, &tokens, row);
	tokens_free(&tokens);
	return (ok);
}

/* Seçilen belgeleri öğrenilmiş sözlükle kelime sayısı vektörlerine çevirir; */
/* sözlüğü değiştirmez. Hata olursa 0 döner. */
int	vectorizer_count(t_vectorizer *vectorizer, const t_dataset *dataset,
		const t_index_list *documents, t_features *features)
{
	const t_document	*document;
	size_t				i;

	if (!features_init(features, documents->count, vectorizer->vocab.count))
		return (0);
	i = 0;
	while (i < documents->count)
	{
		document = &dataset->docs[documents->items[i]];
		features->labels[i] = document->label;
		if (!vectorizer_count_text(vectorizer, document->text,
				&features->rows[i]))
		{
			features_free(features);
			return (0);
		}
		i++;
	}
	return (1);
}

/* Kelime sayılarını yerinde TF-IDF değerlerine çevirir. */
void	vectorizer_apply_tfidf(const t_vectorizer *vectorizer,
		t_features *features)
{
	tfidf_apply_all(&vectorizer->vocab, features->rows, features->count);
}

/* Sözlüğü ve ön işleme kaynaklarını serbest bırakır. */
void	vectorizer_free(t_vectorizer *vectorizer)
{
	vocab_free(&vectorizer->vocab);
	preprocessor_free(&vectorizer->preprocessor);
}
