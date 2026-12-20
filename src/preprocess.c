#include "preprocess.h"
#include "char_ngram.h"
#include "html_entity.h"
#include "lowercase.h"
#include "project_paths.h"
#include "tokenizer.h"
#include <stdlib.h>

/* Komut satırı harfinin adımını açar: l küçük harf, s durak sözcük çıkarma, */
/* k kök bulma, a C tolower, c karakter n-gram. Harf tanınmazsa 0 döner. */
int	preprocess_options_set(t_preprocess_options *options, int flag)
{
	if (flag == 'l')
		options->lowercase = 1;
	else if (flag == 's')
		options->remove_stopwords = 1;
	else if (flag == 'k')
		options->stem = 1;
	else if (flag == 'a')
		options->ascii_lowercase = 1;
	else if (flag == 'c')
		options->char_ngrams = 1;
	else
		return (0);
	return (1);
}

/* Açık olan adımların kaynaklarını yükler; hata olursa 0 döner. */
int	preprocessor_init(t_preprocessor *preprocessor,
		const t_preprocess_options *options)
{
	int	ok;

	preprocessor->options = *options;
	preprocessor->stopwords = NULL;
	preprocessor->stemmer = NULL;
	ok = 1;
	if (options->remove_stopwords)
	{
		preprocessor->stopwords = stopwords_load(STOPWORDS_PATH);
		ok = (preprocessor->stopwords != NULL);
	}
	if (ok && options->stem)
	{
		preprocessor->stemmer = stem_create();
		ok = (preprocessor->stemmer != NULL);
	}
	if (!ok)
		preprocessor_free(preprocessor);
	return (ok);
}

/* HTML kodlarını çözer ve istenirse küçük harfe çevirir. */
static char	*clean_text(const t_preprocess_options *options, const char *text)
{
	char	*decoded;
	char	*lower;

	decoded = html_entity_decode(text);
	if (decoded && options->ascii_lowercase)
		lowercase_ascii(decoded);
	if (!decoded || !options->lowercase)
		return (decoded);
	lower = lowercase_turkish(decoded);
	free(decoded);
	return (lower);
}

/* Metni kelimelere çevirir: temizlik, bölme, durak sözcük, kök, n-gram. */
/* tokens'ı çağıran tokens_free ile boşaltır. Hata olursa 0 döner. */
int	preprocessor_run(t_preprocessor *preprocessor, const char *text,
		t_tokens *tokens)
{
	char	*cleaned;
	int		ok;

	tokens_init(tokens);
	cleaned = clean_text(&preprocessor->options, text);
	if (!cleaned)
		return (0);
	ok = tokenizer_split(cleaned, tokens);
	free(cleaned);
	if (ok && preprocessor->options.remove_stopwords)
		stopwords_remove(preprocessor->stopwords, tokens);
	if (ok && preprocessor->options.stem)
		ok = stem_tokens(preprocessor->stemmer, tokens);
	if (ok && preprocessor->options.char_ngrams)
		ok = char_ngram_tokens(tokens);
	if (!ok)
		tokens_free(tokens);
	return (ok);
}

/* Kapalı adımların kaynağı NULL'dur, sorun olmaz. */
void	preprocessor_free(t_preprocessor *preprocessor)
{
	stopwords_free(&preprocessor->stopwords);
	sb_stemmer_delete(preprocessor->stemmer);
	preprocessor->stemmer = NULL;
}
