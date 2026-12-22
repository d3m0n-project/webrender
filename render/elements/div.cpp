#include "webrender.hpp"
#include "../helpers.hpp"

void render_div(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target)
{
	const double viewport_width = target.width.value > 0 ? target.width.value : display.w;
	const double viewport_height = target.height.value > 0 ? target.height.value : display.h;
	double parent_width = viewport_width, parent_height = viewport_height;
	double parent_x = 0, parent_y = 0;
	if (parent)
	{
		auto parent_element = dynamic_pointer_cast<ElementNode>(parent);
		if (parent_element)
		{
			ElementSize pw = element_attribute_size(*parent_element, "width");
			ElementSize ph = element_attribute_size(*parent_element, "height");
			if (pw.valid) parent_width = pw.resolve(viewport_width, viewport_width, viewport_height);
			if (ph.valid) parent_height = ph.resolve(viewport_height, viewport_width, viewport_height);
			parent_x = element_attribute_size(*parent_element, "x").resolve(viewport_width, viewport_width, viewport_height);
			parent_y = element_attribute_size(*parent_element, "y").resolve(viewport_height, viewport_width, viewport_height);
		}
	}
	ElementSize sx = element_attribute_size(element, "x"), sy = element_attribute_size(element, "y");
	ElementSize sw = element_attribute_size(element, "width"), sh = element_attribute_size(element, "height");
	int x = static_cast<int>(parent_x + (sx.valid ? sx.resolve(parent_width, viewport_width, viewport_height) : 0));
	int y = static_cast<int>(parent_y + (sy.valid ? sy.resolve(parent_height, viewport_width, viewport_height) : 0));
	int width = static_cast<int>(sw.valid ? sw.resolve(parent_width, viewport_width, viewport_height) : 80);
	int height = static_cast<int>(sh.valid ? sh.resolve(parent_height, viewport_width, viewport_height) : 40);
	uint32_t color = element_attribute_color(element, "color", ElementColor(0xff3366ccu, true)).argb;

	if (width <= 0 || height <= 0)
		return;

	if (target.width.value > 0)
		width = std::min(width, target.width.value);
	if (target.height.value > 0)
		height = std::min(height, target.height.value);

	display.draw_rect(x, y, width, height, color);
}
