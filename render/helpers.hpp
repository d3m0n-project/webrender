#pragma once

#include "dom.hpp"
#include "types/size.hpp"
#include "types/color.hpp"

#ifdef STANDALONE_TEST
#include <cstdlib>
#else
#include "stdlib.h"
#endif

inline int element_attribute_int(const ElementNode &element, const char *name, int fallback)
{
	const string value = element.getAttribute(name);
	return value.empty() ? fallback : std::atoi(value.c_str());
}

inline ElementSize element_attribute_size(const ElementNode &element, const char *name)
{
	return parse_element_size(element.getAttribute(name));
}

inline ElementColor element_attribute_color(const ElementNode &element, const char *name, const ElementColor &fallback = ElementColor())
{
	ElementColor color = parse_element_color(element.getAttribute(name));
	return color.valid ? color : fallback;
}
