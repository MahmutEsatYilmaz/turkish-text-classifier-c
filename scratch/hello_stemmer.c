#include <stdio.h>
#include <string.h>
#include "libstemmer.h"

/* Kelimenin kökünü yazdırır, beklenenle aynıysa 0, değilse 1 döner. */
static int	check(struct sb_stemmer *stemmer, const char *word,
		const char *expected)
{
	const char	*stem;

	stem = (const char *)sb_stemmer_stem(stemmer,
			(const sb_symbol *)word, strlen(word));
	if (!stem)
		return (1);
	printf("%s -> %s\n", word, stem);
	return (strcmp(stem, expected) != 0);
}

int	main(void)
{
	struct sb_stemmer	*stemmer;
	int					failed;

	stemmer = sb_stemmer_new("turkish", "UTF_8");
	if (!stemmer)
		return (1);
	failed = check(stemmer, "kitaplarımızdan", "kitap");
	failed += check(stemmer, "kitaplar", "kitap");
	sb_stemmer_delete(stemmer);
	return (failed);
}
