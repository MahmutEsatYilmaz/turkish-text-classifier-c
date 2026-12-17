#include "tokenizer.h"
#include <unicode/uchar.h>
#include <unicode/utf8.h>

#define MIN_LETTERS 2

/* TTC-3600'de kesme işareti yerine kullanılan bütün karakterler. U+0091 ve */
/* U+0092, Windows-1254'ten yanlış çevrilmiş tırnaklardır. */
static int	is_apostrophe(UChar32 character)
{
	return (character == '\'' || character == '`' || character == 0xB4
		|| character == 0x91 || character == 0x92
		|| character == 0x2018 || character == 0x2019
		|| character == 0x2032);
}

/* Harf dizisinin sonuna ilerler, yeterince uzunsa kelime olarak ekler. */
static int	add_word(t_tokens *tokens, const char *text, int32_t *position)
{
	int32_t	start;
	int32_t	next;
	UChar32	character;
	int		letters;

	start = *position;
	next = start;
	letters = 0;
	U8_NEXT(text, next, -1, character);
	while (u_isalpha(character))
	{
		letters++;
		*position = next;
		U8_NEXT(text, next, -1, character);
	}
	if (letters < MIN_LETTERS)
		return (1);
	return (tokens_add(tokens, text + start, *position - start));
}

/* Kesme işaretinden sonraki eki ("'da") atlar. */
static void	skip_suffix(const char *text, int32_t *position)
{
	int32_t	next;
	UChar32	character;

	next = *position;
	U8_NEXT(text, next, -1, character);
	while (u_isalnum(character))
	{
		*position = next;
		U8_NEXT(text, next, -1, character);
	}
}

/* Metni harf dizilerine böler: noktalama, sayılar, tek harfler ve kesme */
/* işaretiyle ayrılan ekler ("Moody's'in") atılır. Bellek yetmezse 0. */
int	tokenizer_split(const char *text, t_tokens *tokens)
{
	int32_t	start;
	int32_t	position;
	UChar32	character;
	int		after_word;

	after_word = 0;
	position = 0;
	while (text[position])
	{
		start = position;
		U8_NEXT(text, position, -1, character);
		if (u_isalpha(character))
		{
			position = start;
			if (!add_word(tokens, text, &position))
				return (0);
			after_word = 1;
		}
		else if (after_word && is_apostrophe(character))
			skip_suffix(text, &position);
		else
			after_word = u_isdigit(character);
	}
	return (1);
}
