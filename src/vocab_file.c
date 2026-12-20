#include "vocab_file.h"
#include "binary.h"
#include "vocab_select.h"
#include <stdio.h>
#include <string.h>

#define MAGIC "TSVOC001"
#define MAX_WORDS 100000000
#define MAX_WORD_LENGTH 4095

/* IDF yazılmaz: belge sayılarından okurken aynı formülle hesaplanır. */
int	vocab_write(FILE *file, const t_vocab *vocab)
{
	const t_vocab_entry	*entry;
	size_t				length;
	int					ok;

	ok = binary_write(file, MAGIC, strlen(MAGIC))
		&& binary_write_size(file, vocab->count)
		&& binary_write_size(file, vocab->distinct_count)
		&& binary_write_size(file, vocab->document_count);
	entry = vocab->entries;
	while (ok && entry)
	{
		length = strlen(entry->word);
		ok = length <= MAX_WORD_LENGTH && binary_write_size(file, length)
			&& binary_write(file, entry->word, length)
			&& binary_write_size(file, entry->total)
			&& binary_write_size(file, entry->document_count);
		entry = entry->hh.next;
	}
	return (ok);
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	vocab_save(const t_vocab *vocab, const char *path)
{
	FILE	*file;
	int		ok;

	file = fopen(path, "wb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = vocab_write(file, vocab);
	if (fclose(file) != 0 || !ok)
	{
		fprintf(stderr, "%s: yazılamadı\n", path);
		return (0);
	}
	return (1);
}

/* Bir kelimeyi okuyup ekler; sırası numarasıdır, tekrarı geçersizdir. */
static int	read_entry(FILE *file, t_vocab *vocab)
{
	t_vocab_entry	*entry;
	char			word[MAX_WORD_LENGTH + 1];
	size_t			length;

	if (!binary_read_size(file, &length, MAX_WORD_LENGTH)
		|| !binary_read(file, word, length))
		return (0);
	word[length] = '\0';
	if (vocab_find(vocab, word))
		return (0);
	entry = vocab_insert(vocab, word);
	return (entry && binary_read_size(file, &entry->total, SIZE_MAX)
		&& binary_read_size(file, &entry->document_count,
			vocab->document_count));
}

/* vocab_write'ın yazdığını okur ve IDF'yi hesaplar. Hata olursa 0 döner; */
/* sözlüğü her durumda çağıran vocab_free ile boşaltır. */
int	vocab_read(FILE *file, t_vocab *vocab)
{
	size_t	count;

	vocab_init(vocab);
	if (!binary_check_magic(file, MAGIC)
		|| !binary_read_size(file, &count, MAX_WORDS)
		|| !binary_read_size(file, &vocab->distinct_count, SIZE_MAX)
		|| !binary_read_size(file, &vocab->document_count, SIZE_MAX))
		return (0);
	while (vocab->count < count)
	{
		if (!read_entry(file, vocab))
			return (0);
	}
	return (vocab_compute_idf(vocab));
}

/* Hata olursa mesaj yazar ve 0 döner. */
int	vocab_load(t_vocab *vocab, const char *path)
{
	FILE	*file;
	int		ok;

	file = fopen(path, "rb");
	if (!file)
	{
		perror(path);
		return (0);
	}
	ok = vocab_read(file, vocab);
	fclose(file);
	if (!ok)
	{
		fprintf(stderr, "%s: geçersiz sözlük dosyası\n", path);
		vocab_free(vocab);
	}
	return (ok);
}
