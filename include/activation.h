#ifndef ACTIVATION_H
# define ACTIVATION_H

# include <stddef.h>

void	activation_relu(double *values, size_t count);
void	activation_softmax(double *values, size_t count);
double	cross_entropy(const double *probabilities, int label);

#endif
