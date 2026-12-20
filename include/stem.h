#ifndef STEM_H
# define STEM_H

# include "tokens.h"
# include <libstemmer.h>

struct sb_stemmer	*stem_create(void);
int					stem_tokens(struct sb_stemmer *stemmer, t_tokens *tokens);

#endif
