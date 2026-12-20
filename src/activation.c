#include "activation.h"
#include <float.h>
#include <math.h>

/* ReLU: negatif değerleri 0 yapar. Ağa doğrusal olmayan davranış kazandırır. */
void	activation_relu(double *values, size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
	{
		if (values[i] < 0)
			values[i] = 0;
		i++;
	}
}

/* p_k = e^(z_k) / toplam(e^(z_j)): skorları toplamı 1 olan olasılıklara */
/* çevirir. Önce en büyük skor çıkarılır; sonuç değişmez ama e^z taşmaz. */
void	activation_softmax(double *values, size_t count)
{
	double	max;
	double	total;
	size_t	i;

	max = values[0];
	i = 1;
	while (i < count)
		max = fmax(max, values[i++]);
	total = 0;
	i = 0;
	while (i < count)
	{
		values[i] = exp(values[i] - max);
		total += values[i++];
	}
	i = 0;
	while (i < count)
		values[i++] /= total;
}

/* -log p(doğru sınıf): model doğru sınıfa ne kadar az olasılık verirse */
/* kayıp o kadar büyür. DBL_MIN, log(0) olmasını önler. */
double	cross_entropy(const double *probabilities, int label)
{
	return (-log(fmax(probabilities[label], DBL_MIN)));
}
