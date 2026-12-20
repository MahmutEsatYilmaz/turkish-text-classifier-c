#ifndef TEXT_H
# define TEXT_H

# include <stddef.h>

int		text_is_valid_utf8(const char *text, size_t size);
void	text_strip_bom(char *text);
size_t	text_count_words(const char *text);

#endif
