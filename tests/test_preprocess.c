#include "preprocess.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#define SENTENCE "Kitaplarımızdan BİRİ, 2023'te İSTANBUL'da çıktı!"
#define BUF_SIZE 256

/* flags içindeki harfler komut satırındakiyle aynıdır: l, s, k, a, c. */
static void	check(const char *flags, const char *text, const char *expected)
{
	t_preprocess_options	options;
	t_preprocessor			preprocessor;
	t_tokens				tokens;
	char					actual[BUF_SIZE];
	size_t					i;

	options.lowercase = (strchr(flags, 'l') != NULL);
	options.remove_stopwords = (strchr(flags, 's') != NULL);
	options.stem = (strchr(flags, 'k') != NULL);
	options.ascii_lowercase = (strchr(flags, 'a') != NULL);
	options.char_ngrams = (strchr(flags, 'c') != NULL);
	assert(preprocessor_init(&preprocessor, &options));
	assert(preprocessor_run(&preprocessor, text, &tokens));
	actual[0] = '\0';
	i = 0;
	while (i < tokens.count)
	{
		strcat(actual, tokens.items[i++]);
		strcat(actual, " ");
	}
	if (strcmp(actual, expected) != 0)
		fprintf(stderr, "[%s] beklenen: %s| çıkan: %s\n", flags, expected,
			actual);
	assert(strcmp(actual, expected) == 0);
	tokens_free(&tokens);
	preprocessor_free(&preprocessor);
}

/* "biri" yalnızca küçük harfe çevrilince durak sözcük olarak tanınır. */
static void	test_option_combinations(void)
{
	check("", SENTENCE, "Kitaplarımızdan BİRİ İSTANBUL çıktı ");
	check("l", SENTENCE, "kitaplarımızdan biri istanbul çıktı ");
	check("s", SENTENCE, "Kitaplarımızdan BİRİ İSTANBUL çıktı ");
	check("k", SENTENCE, "Kitap BİRİ İSTANBUL çık ");
	check("ls", SENTENCE, "kitaplarımızdan istanbul çıktı ");
	check("lk", SENTENCE, "kitap bir istanbul çık ");
	check("sk", SENTENCE, "Kitap BİRİ İSTANBUL çık ");
	check("lsk", SENTENCE, "kitap istanbul çık ");
}

static void	test_apostrophes(void)
{
	check("l", "Ubisoft\xC2\x92un", "ubisoft ");
	check("l", "Ankara’ya Apple`ın TOFAŞ´ta", "ankara apple tofaş ");
	check("l", "Araştırması''nın sonucu", "araştırması sonucu ");
	check("l", "Moody's'in notu", "moody notu ");
	check("l", "'Yeni' dedi", "yeni dedi ");
	check("l", "Win8'in 4K TV", "win tv ");
}

static void	test_html_entities(void)
{
	check("l", "Fenerbah&ccedil;e g&uuml;n&uuml;", "fenerbahçe günü ");
	check("l", "Ali&lsquo;nin &bull;Telefon&amp;tablet", "ali telefon tablet ");
	check("l", "a&b; AT&T & &; son&", "at son ");
}

static void	test_edges(void)
{
	check("lsk", "", "");
	check("lsk", "ve 12 . x", "");
	check("lk", "12 leri", "leri ");
	check("l", "IĞDIR İĞNE Kâr", "ığdır iğne kâr ");
}

/* C tolower Türkçe harfleri bozar; n-gram'lar harf sayar, bayt değil. */
static void	test_experiment_options(void)
{
	check("a", "ISPARTA ÇIĞ İyi", "isparta ÇiĞ İyi ");
	check("c", "çığ", "_çı _çığ _çığ_ çığ çığ_ ığ_ ");
	check("lc", "EV", "_ev _ev_ ev_ ");
}

int	main(void)
{
	test_option_combinations();
	test_apostrophes();
	test_html_entities();
	test_edges();
	test_experiment_options();
	printf("test_preprocess: tamam\n");
	return (0);
}
