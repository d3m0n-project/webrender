#include "webrender.hpp"
#include "rendering_helpers.hpp"

#ifdef STANDALONE_TEST
	#include <algorithm>
	#include <cctype>
	using namespace std;
#else
	#include "runtime/functional.hpp"
	#include "types.h"
#endif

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
		transform(style.begin(), style.end(), style.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
		size_t start = 0;
		while (start < style.size())
		{
			size_t end = style.find(';', start);
			string declaration = style.substr(start, end == string::npos ? string::npos : end - start);
			size_t colon = declaration.find(':');
			if (colon != string::npos)
			{
				string property = declaration.substr(0, colon), value = declaration.substr(colon + 1);
				property.erase(remove_if(property.begin(), property.end(), [](unsigned char c) { return isspace(c); }), property.end());
				value.erase(remove_if(value.begin(), value.end(), [](unsigned char c) { return isspace(c); }), value.end());
				if ((property == "display" && value == "none") || (property == "visibility" && (value == "hidden" || value == "collapse")))
					return false;
			}
			if (end == string::npos) break;
			start = end + 1;
		}
	}
	return true;
}
