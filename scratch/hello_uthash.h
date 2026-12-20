#ifndef HELLO_UTHASH_H
# define HELLO_UTHASH_H

# include <uthash.h>

# define WORD_SIZE 32

/* Sözlükteki bir kelime ve kaç kez geçtiği. */
typedef struct s_word
{
	char			text[WORD_SIZE];
	int				count;
	UT_hash_handle	hh;
}	t_word;

#endif
