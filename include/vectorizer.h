#ifndef VECTORIZER_H
# define VECTORIZER_H

# include "dataset.h"
# include "feature_set.h"
# include "preprocess.h"
# include "split.h"
# include "vocab.h"

typedef struct s_vectorizer_options
{
	t_preprocess_options	preprocess;
	size_t					max_words;
	size_t					min_documents;
}	t_vectorizer_options;

/* Metni vektöre çevirmek için gereken her şey. */
typedef struct s_vectorizer
{
	t_vectorizer_options	options;
	t_preprocessor			preprocessor;
	t_vocab					vocab;
}	t_vectorizer;

int		vectorizer_init(t_vectorizer *vectorizer,
			const t_vectorizer_options *options);
int		vectorizer_fit(t_vectorizer *vectorizer, const t_dataset *dataset,
			const t_index_list *train);
int		vectorizer_count_text(t_vectorizer *vectorizer, const char *text,
			t_sparse *row);
int		vectorizer_count(t_vectorizer *vectorizer, const t_dataset *dataset,
			const t_index_list *documents, t_features *features);
void	vectorizer_apply_tfidf(const t_vectorizer *vectorizer,
			t_features *features);
void	vectorizer_free(t_vectorizer *vectorizer);

#endif
