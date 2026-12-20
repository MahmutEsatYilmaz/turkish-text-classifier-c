#ifndef CLASS_NAMES_H
# define CLASS_NAMES_H

int		class_names_save(char **names, int count, const char *path);
char	**class_names_load(const char *path, int *count);
void	class_names_free(char **names, int count);

#endif
