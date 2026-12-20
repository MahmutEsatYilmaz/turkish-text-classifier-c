#include "experiment.h"
#include "class_names.h"
#include "project_paths.h"
#include "tfidf.h"
#include "vocab_file.h"
#include <stdio.h>
#include <string.h>

/* Kayıtlı kelime sayılarını TF-IDF'ye çevirir; IDF eğitimden gelir. */
static int	apply_tfidf(t_experiment *experiment)
{
	t_vocab	vocab;

	if (!vocab_load(&vocab, VOCAB_PATH))
		return (0);
	tfidf_apply_all(&vocab, experiment->train.rows, experiment->train.count);
	tfidf_apply_all(&vocab, experiment->validation.rows,
		experiment->validation.count);
	vocab_free(&vocab);
	return (1);
}

/* Sözlük boyu, vektörler ve sınıflar aynı vectorize çalıştırmasından */
/* gelmelidir; tutmazsa yükleme reddedilir. */
static int	check_consistency(const t_experiment *experiment)
{
	size_t	i;

	if (experiment->train.dimension != experiment->validation.dimension)
		return (0);
	i = 0;
	while (i < experiment->train.count)
	{
		if (experiment->train.labels[i] < 0
			|| experiment->train.labels[i] >= experiment->class_count)
			return (0);
		i++;
	}
	i = 0;
	while (i < experiment->validation.count)
	{
		if (experiment->validation.labels[i] < 0
			|| experiment->validation.labels[i] >= experiment->class_count)
			return (0);
		i++;
	}
	return (experiment->train.count > 0);
}

/* models/ içindeki eğitim ve doğrulama vektörlerini yükler. Hata olursa */
/* mesaj yazar ve 0 döner. */
int	experiment_load(t_experiment *experiment, int use_tfidf)
{
	int	ok;

	memset(experiment, 0, sizeof(*experiment));
	experiment->class_names = class_names_load(CLASSES_PATH,
			&experiment->class_count);
	ok = experiment->class_names
		&& features_load(&experiment->train, TRAIN_COUNTS_PATH)
		&& features_load(&experiment->validation, VALIDATION_COUNTS_PATH);
	if (ok && !check_consistency(experiment))
	{
		fprintf(stderr, "%s: dosyalar birbiriyle uyuşmuyor, vectorize'ı "
			"yeniden çalıştır\n", MODELS_DIRECTORY);
		ok = 0;
	}
	if (ok && use_tfidf)
		ok = apply_tfidf(experiment);
	if (!ok)
		experiment_free(experiment);
	return (ok);
}

/* Yarım yüklenmiş deneyde de güvenle çağrılabilir. */
void	experiment_free(t_experiment *experiment)
{
	class_names_free(experiment->class_names, experiment->class_count);
	features_free(&experiment->train);
	features_free(&experiment->validation);
	memset(experiment, 0, sizeof(*experiment));
}
