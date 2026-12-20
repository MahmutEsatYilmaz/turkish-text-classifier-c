#include "text.h"
#include <string.h>
#include <unicode/uchar.h>
#include <unicode/ustring.h>
#include <unicode/utf8.h>

#define BOM "\xEF\xBB\xBF"
#define BOM_SIZE 3

/* Metnin ortasında '\0' varsa da geçersiz sayılır. Hedef tampon boş olduğu */
/* için geçerli metinde U_BUFFER_OVERFLOW_ERROR beklenir. */
int	text_is_valid_utf8(const char *text, size_t size)
{
	UErrorCode	err;
	int32_t		length;

	if (size > INT32_MAX || strlen(text) != size)
		return (0);
	err = U_ZERO_ERROR;
	u_strFromUTF8(NULL, 0, &length, text, (int32_t)size, &err);
	return (err == U_BUFFER_OVERFLOW_ERROR || U_SUCCESS(err));
}

/* Dosya başındaki görünmez UTF-8 işaretini (BOM) siler. */
void	text_strip_bom(char *text)
{
	if (strncmp(text, BOM, BOM_SIZE) == 0)
		memmove(text, text + BOM_SIZE, strlen(text + BOM_SIZE) + 1);
}

/* Boşluklarla ayrılmış parçaları sayar; metin geçerli UTF-8 olmalıdır. */
size_t	text_count_words(const char *text)
{
	size_t	count;
	int32_t	i;
	UChar32	character;
	int		in_word;

	count = 0;
	in_word = 0;
	i = 0;
	while (text[i])
	{
		U8_NEXT(text, i, -1, character);
		if (u_isUWhiteSpace(character))
			in_word = 0;
		else if (!in_word)
		{
			in_word = 1;
			count++;
		}
	}
	return (count);
}
