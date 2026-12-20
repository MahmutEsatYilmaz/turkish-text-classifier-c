#include "commands.h"
#include <stdio.h>
#include <string.h>

/* Bütün komutların kısa açıklaması. */
static void	print_usage(const char *program)
{
	fprintf(stderr, "Kullanım:\n"
		"  %s stats <veri_klasörü>\n"
		"  %s preprocess [-l] [-s] [-k] <dosya>\n"
		"     -l küçük harf, -s durak sözcükleri çıkar, -k kök bul\n"
		"  %s split [-s seed] <veri_klasörü>\n"
		"     kopyaları çıkarır, eğitim/doğrulama/test dosyalarını yazar\n"
		"  %s vectorize [-lskac] [-n sözlük] [-m belge] [-b seed] <veri>\n"
		"     -a C tolower, -c karakter n-gram, -b bölünmenin seed'i (42)\n"
		"     -n en sık kaç kelime (5000), -m en az kaç belgede geçmeli (2)\n"
		"  %s nb [-t] [-a alpha]\n"
		"     Naive Bayes: -t TF-IDF ile, -a yumuşatma (1)\n"
		"  %s mlp [-g 128,64] [-r hız] [-b grup] [-e epoch] [-p sabır]"
		" [-n belge] [-s seed] [-o dosya]\n"
		"     sinir ağı: -g gizli katmanlar (256), -r öğrenme hızı (0.1),\n"
		"     -b grup boyu (32), -e en çok epoch (300), -p kayıp kaç epoch\n"
		"     iyileşmezse dur (10, 0: kapalı), -n az belgeyle eğit,\n"
		"     -o ağı dosyaya kaydet\n"
		"  %s test <nb|nb-tfidf|mlp> <model_dosyası> <deney_adı>\n"
		"     kayıtlı modeli test verisinde ölçer\n"
		"  %s predict [-m model_dosyası] <metin>\n"
		"     metnin sınıfını söyler (models/mlp_best.bin)\n",
		program, program, program, program, program, program, program,
		program);
}

/* İlk argümandaki komutu çalıştırır. */
int	main(int ac, char **av)
{
	int	status;

	status = EXIT_USAGE;
	if (ac > 1 && strcmp(av[1], "stats") == 0)
		status = command_stats(ac - 1, av + 1);
	else if (ac > 1 && strcmp(av[1], "preprocess") == 0)
		status = command_preprocess(ac - 1, av + 1);
	else if (ac > 1 && strcmp(av[1], "split") == 0)
		status = command_split(ac - 1, av + 1);
	else if (ac > 1 && strcmp(av[1], "vectorize") == 0)
		status = command_vectorize(ac - 1, av + 1);
	else if (ac > 1 && strcmp(av[1], "nb") == 0)
		status = command_naive_bayes(ac - 1, av + 1);
	else if (ac > 1 && strcmp(av[1], "mlp") == 0)
		status = command_mlp(ac - 1, av + 1);
	else if (ac > 1 && strcmp(av[1], "test") == 0)
		status = command_test(ac - 1, av + 1);
	else if (ac > 1 && strcmp(av[1], "predict") == 0)
		status = command_predict(ac - 1, av + 1);
	if (status == EXIT_USAGE)
		print_usage(av[0]);
	return (status);
}
