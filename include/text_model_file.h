#ifndef TEXT_MODEL_FILE_H
# define TEXT_MODEL_FILE_H

# include "text_model.h"

int	text_model_save(const t_text_model *model, const char *path);
int	text_model_load(t_text_model *model, const char *path);

#endif
