#pragma once

#ifdef STANDALONE_TEST
	#include <cstdint>
	#include <string>
#else
	#include "string.hpp"
	#include "types.h"
#endif

struct ElementColor
{
	uint32_t	argb;
	bool		valid;
	ElementColor(uint32_t value = 0, bool is_valid = false) : argb(value), valid(is_valid) {}
};

inline ElementColor parse_element_color(string value)
{
	if (value.empty()) return ElementColor();
	if (value[0] == '#') value.erase(0, 1);
	if (value.size() == 3)
	{
		string expanded;
		for (char c : value) { expanded += c; expanded += c; }
		value = expanded;
	}
	if (value.size() != 6 && value.size() != 8)
		return ElementColor();

	uint32_t parsed = 0;
	for (char c : value)
	{
		unsigned digit;
		if (c >= '0' && c <= '9')			digit = static_cast<unsigned>(c - '0');
		else if (c >= 'a' && c <= 'f')		digit = static_cast<unsigned>(c - 'a' + 10);
		else if (c >= 'A' && c <= 'F')		digit = static_cast<unsigned>(c - 'A' + 10);
		else return ElementColor();
		parsed = (parsed << 4) | digit;
	}
	if (value.size() == 6)
		parsed |= 0xff000000u;

	return ElementColor(parsed, true);
}
