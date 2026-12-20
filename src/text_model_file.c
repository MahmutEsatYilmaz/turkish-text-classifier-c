#include "text_model_file.h"
#include "binary.h"
#include "mlp_file.h"
#include "preprocess_file.h"
#include "vocab_file.h"
#include <stdlib.h>
#include <string.h>

#define MAX_CLASSES 10000
#define MAX_NAME_LENGTH 255

/* Sınıf adlarını etiket sırasıyla yazar. */
static int	write_names(FILE *file, char **names, int count)
{
	size_t	length;
	int		ok;
	int		i;

	ok = binary_write_size(file, count);
	i = 0;
	while (ok && i < count)
	{
		length = strlen(names[i]);
		ok = length <= MAX_NAME_LENGTH && binary_write_size(file, length)
			&& binary_write(file, names[i], length);
		i++;
	}
	return (ok);
}

/* Adları okur. class_count her an okunan ad sayısıdır; böylece hata olursa */
/* text_model_free doğru çalışır. */
static int	read_names(FILE *file, t_text_model *model)
{
	char	name[MAX_NAME_LENGTH + 1];
	size_t	count;
	size_t	length;

	if (!binary_read_size(file, &count, MAX_CLASSES))
		return (0);
	model->class_names = calloc(count + 1, sizeof(*model->class_names));
	if (!model->class_names)
		return (0);
	while ((size_t)model->class_count < count)
	{
		if (!binary_read_size(file, &length, MAX_NAME_LENGTH)
			|| !binary_read(file, name, length))
			return (0);
		name[length] = '\0';
		model->class_names[model->class_count] = strdup(name);
		if (!model->class_names[model->class_count])
			return (0);
		model->class_count++;
	}
	return (1);
}

/* Dosyada sırayla ağ, ön işleme ayarı, sınıf adları ve sözlük bulunur. */
/* Hata olursa mesaj yazar ve 0 döner. */
int	text_model_save(const t_text_model *model, const char *path)
{
	FILE	*file;
	int		ok;

	file = fopen(path, "wb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = mlp_write(file, &model->mlp)
		&& preprocess_options_write(file,
			&model->vectorizer.options.preprocess)
		&& write_names(file, model->class_names, model->class_count)
		&& vocab_write(file, &model->vectorizer.vocab);
	if (fclose(file) != 0 || !ok)
	{
		fprintf(stderr, "%s: yazılamadı\n", path);
		return (0);
	}
	return (1);
}

/* Parçaları okur ve boylarının birbirini tuttuğunu kontrol eder. */
static int	read_model(FILE *file, t_text_model *model)
{
	const t_mlp				*mlp;
	t_vectorizer_options	options;

	mlp = &model->mlp;
	memset(&options, 0, sizeof(options));
	return (mlp_read(file, &model->mlp)
		&& preprocess_options_read(file, &options.preprocess)
		&& vectorizer_init(&model->vectorizer, &options)
		&& read_names(file, model)
		&& vocab_read(file, &model->vectorizer.vocab)
		&& mlp->layers[0].input_count == model->vectorizer.vocab.count
		&& mlp->layers[mlp->layer_count - 1].output_count
		== (size_t)model->class_count);
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	text_model_load(t_text_model *model, const char *path)
{
	FILE	*file;
	int		ok;

	memset(model, 0, sizeof(*model));
	file = fopen(path, "rb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = read_model(file, model);
	fclose(file);
	if (!ok)
	{
		fprintf(stderr, "%s: geçersiz model dosyası\n", path);
		text_model_free(model);
	}
	return (ok);
}
