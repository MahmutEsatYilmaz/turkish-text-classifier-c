#include "tokens.h"
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 64

/* Boş liste; tokens_free ile boşaltılabilir. */
void	tokens_init(t_tokens *tokens)
{
	memset(tokens, 0, sizeof(*tokens));
}

/* start'tan başlayan length baytı kopyalayıp ekler; bellek yetmezse 0. */
int	tokens_add(t_tokens *tokens, const char *start, size_t length)
{
	char	**items;
	char	*copy;
	size_t	capacity;

	if (tokens->count == tokens->capacity)
	{
		capacity = tokens->capacity * 2;
		if (capacity == 0)
			capacity = INITIAL_CAPACITY;
		items = realloc(tokens->items, capacity * sizeof(*items));
		if (!items)
			return (0);
		tokens->items = items;
		tokens->capacity = capacity;
	}
	copy = strndup(start, length);
	if (!copy)
		return (0);
	tokens->items[tokens->count++] = copy;
	return (1);
}

/* Kelimeleri ve listeyi serbest bırakır. */
void	tokens_free(t_tokens *tokens)
{
	size_t	i;

	i = 0;
	while (i < tokens->count)
		free(tokens->items[i++]);
	free(tokens->items);
	tokens_init(tokens);
}
