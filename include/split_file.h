#ifndef SPLIT_FILE_H
# define SPLIT_FILE_H

# include "split.h"

/* document_count, bölünen veri setinin toplam belge sayısıdır. Dosyaya */
/* yazılır; okurken tutmazsa sıralar kaymış demektir ve okuma reddedilir. */
int	split_save(const t_split *split, const char *directory, uint64_t seed,
		size_t document_count);
int	split_load(t_split *split, const char *directory, uint64_t seed,
		size_t document_count);

#endif
