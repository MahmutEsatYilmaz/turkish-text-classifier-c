#ifndef REPORT_FILE_H
# define REPORT_FILE_H

# include "metrics.h"

/* name, deneyin adıdır; dosyalar results/ klasörüne yazılır. Hata olursa */
/* mesaj yazar ve 0 döner. */
int	report_save_metrics(const t_metrics *metrics, char **class_names,
		const char *name);
int	report_save_matrix(const t_confusion *matrix, char **class_names,
		const char *name);

#endif
