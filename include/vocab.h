#ifndef VOCAB_H
# define VOCAB_H

# include "tokens.h"
# include <uthash.h>

/* total: eğitimde toplam geçiş. document_count: geçtiği eğitim belgesi */
/* sayısı (df). last_document: aynı belgeyi iki kez saymamak için. */
typedef struct s_vocab_entry
{
	char			*word;
	int				index;
	size_t			total;
	size_t			document_count;
	size_t			last_document;
	UT_hash_handle	hh;
}	t_vocab_entry;

/* idf, kelimenin index'iyle okunur. distinct_count: eleme öncesindeki */
/* farklı kelime sayısı. */
typedef struct s_vocab
{
	t_vocab_entry	*entries;
	double			*idf;
	size_t			count;
	size_t			distinct_count;
	size_t			document_count;
}	t_vocab;

void			vocab_init(t_vocab *vocab);
t_vocab_entry	*vocab_insert(t_vocab *vocab, const char *word);
int				vocab_add_document(t_vocab *vocab, const t_tokens *tokens);
t_vocab_entry	*vocab_find(const t_vocab *vocab, const char *word);
void			vocab_free(t_vocab *vocab);

#endif
