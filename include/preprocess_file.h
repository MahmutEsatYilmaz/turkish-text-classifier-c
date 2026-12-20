#ifndef PREPROCESS_FILE_H
# define PREPROCESS_FILE_H

# include "preprocess.h"
# include <stdio.h>

int	preprocess_options_write(FILE *file, const t_preprocess_options *options);
int	preprocess_options_read(FILE *file, t_preprocess_options *options);
int	preprocess_options_save(const t_preprocess_options *options,
		const char *path);
int	preprocess_options_load(t_preprocess_options *options, const char *path);

#endif
