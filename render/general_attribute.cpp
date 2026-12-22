#include "webrender.hpp"
#include "helpers.hpp"
#include <algorithm>

static bool has_attribute(const ElementNode &element, const char *name)
{
	return element.hasAttribute(name);
}

bool handle_general_attributes(const ElementNode &element)
{
	// MDN global attributes with display or rendering behavior supported here.
	if (has_attribute(element, "hidden") || (has_attribute(element, "popover") && element.getAttribute("popover") != "manual"))
		return false;
	if (has_attribute(element, "style"))
	{
		string style = element.getAttribute("style");
		std::transform(style.begin(), style.end(), style.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
		if (style.find("display:none") != string::npos || style.find("display: none") != string::npos ||
			style.find("visibility:hidden") != string::npos || style.find("visibility: hidden") != string::npos)
			return false;
	}
	return true;
}
