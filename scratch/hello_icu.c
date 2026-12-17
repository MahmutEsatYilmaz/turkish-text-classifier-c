#include <stdio.h>
#include <string.h>
#include <unicode/ustring.h>

#define BUF_SIZE 256

/* Metni verilen yerel ayara göre küçük harfe çevirir; hata olursa 0 döner. */
static int	to_lower(const char *text, const char *locale, char *out)
{
	UChar		wide[BUF_SIZE];
	UChar		lower[BUF_SIZE];
	UErrorCode	err;

	err = U_ZERO_ERROR;
	u_strFromUTF8(wide, BUF_SIZE, NULL, text, -1, &err);
	u_strToLower(lower, BUF_SIZE, wide, -1, locale, &err);
	u_strToUTF8(out, BUF_SIZE, NULL, lower, -1, &err);
	return (U_SUCCESS(err));
}

/* Sonucu yazdırır, beklenenle aynıysa 0, değilse 1 döner. */
static int	check(const char *locale, const char *expected)
{
	char	out[BUF_SIZE];

	if (!to_lower("İSTANBUL IŞIK", locale, out))
		return (1);
	printf("%s: %s\n", locale, out);
	return (strcmp(out, expected) != 0);
}

/* İngilizce ayarda "İ", "i" + birleşik nokta (U+0307) olur. */
int	main(void)
{
	int	failed;

	failed = check("tr", "istanbul ışık");
	failed += check("en", "i\xCC\x87stanbul işik");
	return (failed);
}
