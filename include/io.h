#ifndef IO_H
# define IO_H

# include <stddef.h>

char	*io_join_path(const char *directory, const char *name);
char	*io_read_file(const char *path, size_t *size);
int		io_make_directory(const char *path);
int		io_parse_size(const char *text, size_t *value);
int		io_parse_positive(const char *text, double *value);

#endif
