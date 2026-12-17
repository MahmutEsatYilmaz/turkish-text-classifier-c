#include "tokenizer.h"
#include "vocab.h"
#include "vocab_select.h"
#include <assert.h>
#include <stdio.h>

static void	add(t_vocab *vocab, const char *text)
{
	t_tokens	tokens;

	tokens_init(&tokens);
	assert(tokenizer_split(text, &tokens));
	assert(vocab_add_document(vocab, &tokens));
	tokens_free(&tokens);
}

/* "maç" üç kez ama iki belgede geçer. En az iki belge şartıyla "gol" ve */
/* "borsa" elenir, sözlük boyu 1 olunca yalnızca en sık kelime kalır. */
int	main(void)
{
	t_vocab	vocab;

	vocab_init(&vocab);
	add(&vocab, "maç gol maç");
	add(&vocab, "maç takım");
	add(&vocab, "borsa takım");
	assert(vocab_find(&vocab, "maç")->total == 3);
	assert(vocab_find(&vocab, "maç")->document_count == 2);
	assert(vocab_select(&vocab, 10, 2));
	assert(vocab.count == 2 && vocab.distinct_count == 4);
	assert(vocab_find(&vocab, "maç")->index == 0);
	assert(vocab_find(&vocab, "takım")->index == 1);
	assert(vocab_select(&vocab, 1, 2));
	assert(vocab.count == 1 && vocab_find(&vocab, "maç"));
	vocab_free(&vocab);
	printf("test_vocab: tamam\n");
	return (0);
}
