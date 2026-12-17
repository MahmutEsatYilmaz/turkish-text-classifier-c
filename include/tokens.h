#ifndef TOKENS_H
# define TOKENS_H

# include <stddef.h>

typedef struct s_tokens
{
	char	**items;
	size_t	count;
	size_t	capacity;
}	t_tokens;

void	tokens_init(t_tokens *tokens);
int		tokens_add(t_tokens *tokens, const char *start, size_t length);
void	tokens_free(t_tokens *tokens);

#endif
