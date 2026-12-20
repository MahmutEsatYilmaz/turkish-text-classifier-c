#ifndef VOCAB_SELECT_H
# define VOCAB_SELECT_H

# include "vocab.h"

int	vocab_select(t_vocab *vocab, size_t max_words, size_t min_documents);
int	vocab_compute_idf(t_vocab *vocab);

#endif
