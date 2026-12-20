#include "html_entity.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 10

/* text bir kodla ("&uuml;") başlıyorsa uzunluğunu, yoksa 0 döndürür. */
static size_t	get_entity_length(const char *text)
{
	size_t	length;

	if (text[0] != '&')
		return (0);
	length = 1;
	if (text[length] == '#')
		length++;
	while (length <= MAX_NAME_LENGTH && isalnum((unsigned char)text[length]))
		length++;
	if (length < 3 || text[length] != ';')
		return (0);
	return (length + 1);
}

/* Kelimenin içinde geçebilen kodların harfini, kalanlar (&bull; gibi) için */
/* boşluk döndürür. length, '&' ve ';' dahil kodun uzunluğudur. */
static const char	*find_replacement(const char *entity, size_t length)
{
	static const char *const	entities[][2] = {
	{"uuml", "ü"}, {"Uuml", "Ü"}, {"ouml", "ö"}, {"Ouml", "Ö"},
	{"ccedil", "ç"}, {"Ccedil", "Ç"}, {"acirc", "â"}, {"Acirc", "Â"},
	{"ecirc", "ê"}, {"Ecirc", "Ê"}, {"icirc", "î"}, {"Icirc", "Î"},
	{"ucirc", "û"}, {"Ucirc", "Û"}, {"atilde", "ã"}, {"euml", "ë"},
	{"iacute", "í"}, {"oacute", "ó"}, {"uacute", "ú"},
	{"lsquo", "‘"}, {"rsquo", "’"}, {NULL, " "}};
	size_t						i;

	i = 0;
	while (entities[i][0])
	{
		if (strlen(entities[i][0]) == length - 2
			&& strncmp(entities[i][0], entity + 1, length - 2) == 0)
			return (entities[i][1]);
		i++;
	}
	return (entities[i][1]);
}

/* HTML kodlarını harfe çevirir. Her karşılık koddan kısa olduğu için metnin */
/* kendi boyu yeterlidir. Sonucu çağıran serbest bırakır. */
char	*html_entity_decode(const char *text)
{
	char		*result;
	char		*out;
	const char	*replacement;
	size_t		length;

	result = malloc(strlen(text) + 1);
	if (!result)
		return (NULL);
	out = result;
	while (*text)
	{
		length = get_entity_length(text);
		if (length == 0)
			*out++ = *text++;
		else
		{
			replacement = find_replacement(text, length);
			memcpy(out, replacement, strlen(replacement));
			out += strlen(replacement);
			text += length;
		}
	}
	*out = '\0';
	return (result);
}
