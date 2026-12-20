#ifndef VOCAB_FILE_H
# define VOCAB_FILE_H

# include "vocab.h"
# include <stdio.h>

int	vocab_write(FILE *file, const t_vocab *vocab);
int	vocab_read(FILE *file, t_vocab *vocab);
int	vocab_save(const t_vocab *vocab, const char *path);
int	vocab_load(t_vocab *vocab, const char *path);

#endif
