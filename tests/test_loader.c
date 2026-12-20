#include "dataset.h"
#include "loader.h"
#include "text.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#define FIXTURES "tests/fixtures/loader"

/* Sınıflar ve belgeler ada göre sıralı, BOM silinmiş, bozuk belge atlanmış */
/* ve .txt olmayan dosya okunmamış olmalıdır. */
static void	test_fixtures(void)
{
	t_dataset	dataset;

	assert(load_dataset(&dataset, FIXTURES));
	assert(dataset.class_count == 2);
	assert(strcmp(dataset.class_names[0], "ekonomi") == 0);
	assert(strcmp(dataset.class_names[1], "spor") == 0);
	assert(dataset.count == 3 && dataset.skipped == 1);
	assert(strcmp(dataset.docs[0].text, "Dolar güne  yükselişle\nbaşladı")
		== 0);
	assert(strcmp(dataset.docs[1].text, "Şirket kâr açıkladı") == 0);
	assert(dataset.docs[1].label == 0 && dataset.docs[2].label == 1);
	dataset_free(&dataset);
}

static void	test_errors(void)
{
	t_dataset	dataset;

	assert(!load_dataset(&dataset, "tests/fixtures/missing"));
	assert(!load_dataset(&dataset, FIXTURES "/spor"));
	assert(dataset.count == 0 && dataset.docs == NULL);
}

/* U+00A0 (bölünmez boşluk) da kelimeleri ayırır. */
static void	test_text(void)
{
	assert(text_count_words("") == 0);
	assert(text_count_words(" \t\n") == 0);
	assert(text_count_words("  çok  güzel\nşey ") == 3);
	assert(text_count_words("Maç\xC2\xA0" "bitti") == 2);
	assert(text_is_valid_utf8("", 0));
	assert(text_is_valid_utf8("ığüşöç", strlen("ığüşöç")));
	assert(!text_is_valid_utf8("\xC5", 1));
	assert(!text_is_valid_utf8("a\0b", 3));
}

int	main(void)
{
	test_fixtures();
	test_errors();
	test_text();
	printf("test_loader: tamam\n");
	return (0);
}
