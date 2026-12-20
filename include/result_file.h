#ifndef RESULT_FILE_H
# define RESULT_FILE_H

# include <stdio.h>

FILE	*result_open(const char *name, const char *suffix);
int		result_close(FILE *file, const char *name);

#endif
