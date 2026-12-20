#include "lowercase.h"
#include <ctype.h>
#include <stdlib.h>
#include <unicode/ustring.h>

/* ICU'da ilk çağrı yalnızca gereken boyu ölçer, ikincisi dönüştürür. */
static UChar	*to_utf16(const char *text)
{
	UErrorCode	err;
	UChar		*wide;
	int32_t		length;

	err = U_ZERO_ERROR;
	u_strFromUTF8(NULL, 0, &length, text, -1, &err);
	if (U_FAILURE(err) && err != U_BUFFER_OVERFLOW_ERROR)
		return (NULL);
	wide = malloc((length + 1) * sizeof(*wide));
	if (!wide)
		return (NULL);
	err = U_ZERO_ERROR;
	u_strFromUTF8(wide, length + 1, NULL, text, -1, &err);
	return (wide);
}

/* Türkçe kuralla küçültür: I -> ı, İ -> i. */
static UChar	*to_lower(const UChar *wide)
{
	UErrorCode	err;
	UChar		*lower;
	int32_t		length;

	err = U_ZERO_ERROR;
	length = u_strToLower(NULL, 0, wide, -1, "tr", &err);
	if (U_FAILURE(err) && err != U_BUFFER_OVERFLOW_ERROR)
		return (NULL);
	lower = malloc((length + 1) * sizeof(*lower));
	if (!lower)
		return (NULL);
	err = U_ZERO_ERROR;
	u_strToLower(lower, length + 1, wide, -1, "tr", &err);
	return (lower);
}

/* ICU'nun UTF-16 metnini UTF-8'e çevirir; hata olursa NULL döner. */
static char	*to_utf8(const UChar *wide)
{
	UErrorCode	err;
	char		*text;
	int32_t		length;

	err = U_ZERO_ERROR;
	u_strToUTF8(NULL, 0, &length, wide, -1, &err);
	if (U_FAILURE(err) && err != U_BUFFER_OVERFLOW_ERROR)
		return (NULL);
	text = malloc(length + 1);
	if (!text)
		return (NULL);
	err = U_ZERO_ERROR;
	u_strToUTF8(text, length + 1, NULL, wide, -1, &err);
	return (text);
}

/* Yeni bir metin döndürür (çağıran serbest bırakır); hata olursa NULL. */
char	*lowercase_turkish(const char *text)
{
	UChar	*wide;
	UChar	*lower;
	char	*result;

	lower = NULL;
	result = NULL;
	wide = to_utf16(text);
	if (wide)
		lower = to_lower(wide);
	if (lower)
		result = to_utf8(lower);
	free(wide);
	free(lower);
	return (result);
}

/* C'nin tolower'ı yerinde uygular: "I" yanlışlıkla "i" olur; Ç, Ğ, İ, Ö, Ş */
/* ve Ü ise büyük kalır. */
void	lowercase_ascii(char *text)
{
	while (*text)
	{
		*text = (char)tolower((unsigned char)*text);
		text++;
	}
}
