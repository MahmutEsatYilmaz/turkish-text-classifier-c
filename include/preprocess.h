#ifndef PREPROCESS_H
# define PREPROCESS_H

# include "stem.h"
# include "stopwords.h"
# include "tokens.h"

/* Ablasyon deneylerinde açılıp kapanan adımlar (0 veya 1). */
typedef struct s_preprocess_options
{
	int	lowercase;
	int	remove_stopwords;
	int	stem;
}	t_preprocess_options;

/* Kapalı adımın kaynağı NULL kalır. */
typedef struct s_preprocessor
{
	t_preprocess_options	options;
	t_stopword				*stopwords;
	struct sb_stemmer		*stemmer;
}	t_preprocessor;

int		preprocess_options_set(t_preprocess_options *options, int flag);
int		preprocessor_init(t_preprocessor *preprocessor,
			const t_preprocess_options *options);
int		preprocessor_run(t_preprocessor *preprocessor, const char *text,
			t_tokens *tokens);
void	preprocessor_free(t_preprocessor *preprocessor);

#endif
