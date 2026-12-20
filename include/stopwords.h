#ifndef STOPWORDS_H
# define STOPWORDS_H

# include "tokens.h"
# include <uthash.h>

typedef struct s_stopword
{
	char			*text;
	UT_hash_handle	hh;
}	t_stopword;

t_stopword	*stopwords_load(const char *path);
void		stopwords_remove(t_stopword *stopwords, t_tokens *tokens);
void		stopwords_free(t_stopword **stopwords);

#endif
