#pragma once

#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <cctype>
#include <string>

enum class ElementSizeUnit { Pixels, Percent, ViewportWidth, ViewportHeight, Invalid };

struct ElementSize
{
	double				value;
	ElementSizeUnit		unit;
	bool				valid;
	ElementSize(double amount = 0, ElementSizeUnit size_unit = ElementSizeUnit::Invalid, bool is_valid = false) : value(amount), unit(size_unit), valid(is_valid) {}
	double resolve(double parent_extent, double viewport_width, double viewport_height) const
	{
		switch (unit)
		{
			case ElementSizeUnit::Pixels:				return value;
			case ElementSizeUnit::Percent:				return parent_extent * value / 100.0;
			case ElementSizeUnit::ViewportWidth:		return viewport_width * value / 100.0;
			case ElementSizeUnit::ViewportHeight:		return viewport_height * value / 100.0;
			default:									return 0;
		}
	}
};

inline ElementSize parse_element_size(const std::string &input)
{
	char *end = nullptr;
	std::string normalized = input;
	while (!normalized.empty() && std::isspace(static_cast<unsigned char>(normalized.front())))
		normalized.erase(normalized.begin());

	while (!normalized.empty() && std::isspace(static_cast<unsigned char>(normalized.back())))
		normalized.pop_back();

	std::transform(normalized.begin(), normalized.end(), normalized.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
	double amount = std::strtod(normalized.c_str(), &end);
	if (end == normalized.c_str() || !std::isfinite(amount))
		return ElementSize();

	std::string suffix(end);
	if (suffix.empty() || suffix == "px")		return ElementSize(amount, ElementSizeUnit::Pixels, true);
	if (suffix == "%")							return ElementSize(amount, ElementSizeUnit::Percent, true);
	if (suffix == "vw")							return ElementSize(amount, ElementSizeUnit::ViewportWidth, true);
	if (suffix == "vh")							return ElementSize(amount, ElementSizeUnit::ViewportHeight, true);

	return ElementSize();
}
