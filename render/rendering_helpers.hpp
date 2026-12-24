#pragma once

#include "dom.hpp"
#include "types/size.hpp"
#include "types/color.hpp"

#ifdef STANDALONE_TEST
	#include <cstdlib>
	#include <algorithm>
	#include <cctype>
	using namespace std;
#else
	#include "stdlib.h"
	#include "types.h"
	#include "algorithm.h"
#endif

inline int element_attribute_int(const ElementNode &element, const char *name, int fallback)
{
	const string value = element.getAttribute(name);
	return value.empty() ? fallback : atoi(value.c_str());
}

inline ElementSize element_attribute_size(const ElementNode &element, const char *name)
{
	return parse_element_size(element.getAttribute(name));
}

struct ElementBox { int x, y, width, height; };

inline ElementBox element_box(const ElementNode &element, const DOMNode *parent, int viewport_width, int viewport_height, int default_width, int default_height, int origin_x = 0, int origin_y = 0)
{
	double parent_x = origin_x, parent_y = origin_y;
	double parent_width = viewport_width, parent_height = viewport_height;
	if (parent)
	{
		const ElementNode *p = dynamic_cast<const ElementNode *>(parent);
		if (p)
		{
			ElementSize px = element_attribute_size(*p, "x"), py = element_attribute_size(*p, "y");
			ElementSize pw = element_attribute_size(*p, "width"), ph = element_attribute_size(*p, "height");
			parent_x = origin_x + (px.valid ? px.resolve(viewport_width, viewport_width, viewport_height) : 0);
			parent_y = origin_y + (py.valid ? py.resolve(viewport_height, viewport_width, viewport_height) : 0);
			if (pw.valid) parent_width = pw.resolve(viewport_width, viewport_width, viewport_height);
			if (ph.valid) parent_height = ph.resolve(viewport_height, viewport_width, viewport_height);
		}
	}
	ElementSize sx = element_attribute_size(element, "x"), sy = element_attribute_size(element, "y");
	ElementSize sw = element_attribute_size(element, "width"), sh = element_attribute_size(element, "height");
	return {static_cast<int>(parent_x + (sx.valid ? sx.resolve(parent_width, viewport_width, viewport_height) : 8)),
		static_cast<int>(parent_y + (sy.valid ? sy.resolve(parent_height, viewport_width, viewport_height) : 8)),
		static_cast<int>(sw.valid ? sw.resolve(parent_width, viewport_width, viewport_height) : default_width),
		static_cast<int>(sh.valid ? sh.resolve(parent_height, viewport_width, viewport_height) : default_height)};
}

inline ElementColor element_attribute_color(const ElementNode &element, const char *name, const ElementColor &fallback = ElementColor())
{
	ElementColor color = parse_element_color(element.getAttribute(name));
	return color.valid ? color : fallback;
}
