#ifndef BINARY_H
# define BINARY_H

# include <stddef.h>
# include <stdint.h>
# include <stdio.h>

/* Başarılıysa 1, değilse 0 dönerler. Sayılar bilgisayarın kendi bayt */
/* sırasıyla yazılır; dosyalar aynı tür bilgisayarda okunmalıdır. */
int	binary_write(FILE *file, const void *data, size_t size);
int	binary_read(FILE *file, void *data, size_t size);
int	binary_write_size(FILE *file, size_t value);
int	binary_read_size(FILE *file, size_t *value, size_t limit);
int	binary_check_magic(FILE *file, const char *magic);

#endif
