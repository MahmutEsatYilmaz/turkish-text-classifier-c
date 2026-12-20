#include "text_model_file.h"
#include "vocab_select.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MODEL_FILE "build/tests/text_model.bin"

/* Eğitim belgesi ekler; metin modelin kendi ön işlemesinden geçer. */
static void	add(t_text_model *model, const char *text)
{
	t_tokens	tokens;

	assert(preprocessor_run(&model->vectorizer.preprocessor, text, &tokens));
	assert(vocab_add_document(&model->vectorizer.vocab, &tokens));
	tokens_free(&tokens);
}

/* Elle kurulan ağ: "maç" (0) spor'a, "borsa" (1) ekonomi'ye 5 puan verir; */
/* ekonomi ayrıca 1 puan önde başlar. */
static void	save_model(char **names)
{
	static const size_t		sizes[] = {2, 2};
	t_vectorizer_options	options;
	t_text_model			model;

	memset(&options, 0, sizeof(options));
	options.preprocess.lowercase = 1;
	options.preprocess.stem = 1;
	assert(vectorizer_init(&model.vectorizer, &options));
	add(&model, "maç maç borsa");
	assert(vocab_select(&model.vectorizer.vocab, 10, 1));
	assert(mlp_init(&model.mlp, sizes, 1, 1));
	memset(model.mlp.layers[0].weights, 0, 4 * sizeof(double));
	model.class_names = names;
	model.class_count = 2;
	assert(vocab_find(&model.vectorizer.vocab, "maç")->index == 0);
	model.mlp.layers[0].biases[0] = 1;
	model.mlp.layers[0].weights[1] = 5;
	model.mlp.layers[0].weights[2] = 5;
	assert(text_model_save(&model, MODEL_FILE));
	vectorizer_free(&model.vectorizer);
	mlp_free(&model.mlp);
}

/* Yüklenen model büyük harfi ve eki eğitimdeki gibi işlemelidir: "MAÇLAR" */
/* sözlükteki "maç" olur. Bilinmeyen metinde known_words 0'dır. */
static void	check_loaded(void)
{
	t_text_model	model;
	const double	*probabilities;
	size_t			known;

	assert(text_model_load(&model, MODEL_FILE));
	assert(model.class_count == 2 && !strcmp(model.class_names[1], "spor"));
	assert(model.vectorizer.options.preprocess.stem);
	assert(!model.vectorizer.options.preprocess.remove_stopwords);
	probabilities = text_model_classify(&model, "MAÇLAR MAÇ", &known);
	assert(probabilities && known == 1 && probabilities[1] > 0.9);
	probabilities = text_model_classify(&model, "Borsa, maç!", &known);
	assert(probabilities && known == 2);
	probabilities = text_model_classify(&model, "zürafa", &known);
	assert(probabilities && known == 0);
	assert(probabilities[0] > 0.73 && probabilities[0] < 0.74);
	text_model_free(&model);
}

/* Her uzunlukta kesilmiş dosya reddedilmeli, bellek de sızmamalıdır. */
static void	check_truncated(void)
{
	t_text_model	model;
	FILE			*file;
	long			size;

	file = fopen(MODEL_FILE, "rb");
	assert(file && fseek(file, 0, SEEK_END) == 0);
	size = ftell(file);
	fclose(file);
	assert(freopen("/dev/null", "w", stderr));
	while (size-- > 0)
	{
		assert(truncate(MODEL_FILE, size) == 0);
		assert(!text_model_load(&model, MODEL_FILE));
	}
}

int	main(void)
{
	char	*names[2];

	names[0] = "ekonomi";
	names[1] = "spor";
	save_model(names);
	check_loaded();
	check_truncated();
	printf("test_text_model: tamam\n");
	return (0);
}
