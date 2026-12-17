#ifndef IO_H
# define IO_H

# include <stddef.h>

char	*io_join_path(const char *directory, const char *name);
char	*io_read_file(const char *path, size_t *size);

#endif
