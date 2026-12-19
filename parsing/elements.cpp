#ifdef STANDALONE_TEST
	#include <strings.h>
#else
	#include "stdlib.h"
#endif


bool is_self_closing_element(const char *name)
{
	static const char *lst[] = {"area", "base", "br", "col", "embed", "hr", "img", "input", "link", "meta", "source", "track", "wbr", "param"};
	for (size_t i=0; i<sizeof(lst)/sizeof(lst[0]); i++)
	{
		if (!strcasecmp(name, lst[i]))
			return true;
	}
	return false;
}
