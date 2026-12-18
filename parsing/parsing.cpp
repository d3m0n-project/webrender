#include "webrenderer.hpp"
#include "types.h"
#include "stdlib.h"

#define CHARSET_SPACE	" \t\n\r\v\f"

static void skip_charset(const char *str, size_t *i, char *charset)
{
	while (str[*i] && strchr(charset, str[*i]))
		(*i)++;
}



#define SKIP_SPACE()	skip_charset(text, &i, CHARSET_SPACE);

int	parse(const char *text)
{
	size_t i = 0;
	SKIP_SPACE()
}
