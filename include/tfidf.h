#ifndef TFIDF_H
# define TFIDF_H

# include "sparse.h"
# include "tokens.h"
# include "vocab.h"

int		tfidf_count_words(const t_vocab *vocab, const t_tokens *tokens,
			t_sparse *vector);
void	tfidf_apply(const t_vocab *vocab, t_sparse *vector);
void	tfidf_apply_all(const t_vocab *vocab, t_sparse *vectors, size_t count);

#endif
