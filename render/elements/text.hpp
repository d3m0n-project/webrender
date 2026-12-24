#pragma once

#include "../rendering_helpers.hpp"

inline string element_text_content(const DOMNode &node)
{
	string text;
	for (const auto &child : node.children)
	{
		if (auto value = dynamic_pointer_cast<TextNode>(child))
			text += value->text;
	}
	return text;
}

inline uint32_t element_text_color(const ElementNode &element)
{
	return element_attribute_color(element, "color", ElementColor(0xff202020u, true)).argb;
}

inline ElementBox text_element_box(const Display &display, const ElementNode &element, const DOMNode *parent, Rect &target, int width = 300, int height = 32)
{
	int vw = target.width.get() > 0 ? static_cast<int>(target.width.get()) : display.w;
	int vh = target.height.get() > 0 ? static_cast<int>(target.height.get()) : display.h;
	return element_box(element, parent, vw, vh, width, height, target.location.x, target.location.y);
}
