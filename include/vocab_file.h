#ifndef VOCAB_FILE_H
# define VOCAB_FILE_H

# include "vocab.h"

int	vocab_save(const t_vocab *vocab, const char *path);
int	vocab_load(t_vocab *vocab, const char *path);

#endif
