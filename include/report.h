#ifndef REPORT_H
# define REPORT_H

# include "metrics.h"

void	report_print(const t_metrics *metrics, const t_confusion *matrix,
			char **class_names);

#endif
