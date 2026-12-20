#ifndef COMMANDS_H
# define COMMANDS_H

# define EXIT_USAGE 2

int	command_stats(int ac, char **av);
int	command_vectorize(int ac, char **av);
int	command_preprocess(int ac, char **av);
int	command_mlp(int ac, char **av);
int	command_naive_bayes(int ac, char **av);
int	command_predict(int ac, char **av);
int	command_test(int ac, char **av);
int	command_split(int ac, char **av);

#endif
