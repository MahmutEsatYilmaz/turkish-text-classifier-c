#include "stem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Sonuç sb_stemmer_delete ile serbest bırakılır. */
struct sb_stemmer	*stem_create(void)
{
	struct sb_stemmer	*stemmer;

	stemmer = sb_stemmer_new("turkish", "UTF_8");
	if (!stemmer)
		fprintf(stderr, "Türkçe kök bulucu başlatılamadı\n");
	return (stemmer);
}

/* Her kelimeyi köküyle değiştirir; bellek yetmezse 0 döner. Snowball */
/* yalnızca küçük harfli ekleri tanır; kelimenin tamamını ek sayıp boş kök */
/* üretirse kelime olduğu gibi kalır. */
int	stem_tokens(struct sb_stemmer *stemmer, t_tokens *tokens)
{
	const sb_symbol	*stem;
	char			*copy;
	size_t			i;

	i = 0;
	while (i < tokens->count)
	{
		stem = sb_stemmer_stem(stemmer, (const sb_symbol *)tokens->items[i],
				strlen(tokens->items[i]));
		if (!stem)
			return (0);
		if (sb_stemmer_length(stemmer) > 0)
		{
			copy = strndup((const char *)stem, sb_stemmer_length(stemmer));
			if (!copy)
				return (0);
			free(tokens->items[i]);
			tokens->items[i] = copy;
		}
		i++;
	}
	return (1);
}
