#include "webrender.hpp"
#include "../helpers.hpp"

void render_div(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target)
{
	const double viewport_width = target.width.value > 0 ? target.width.value : display.w;
	const double viewport_height = target.height.value > 0 ? target.height.value : display.h;
	ElementBox box = element_box(element, parent.get(), static_cast<int>(viewport_width), static_cast<int>(viewport_height), 80, 40);
	int x = box.x, y = box.y, width = box.width, height = box.height;
	uint32_t color = element_attribute_color(element, "color", ElementColor(0xff3366ccu, true)).argb;

	if (width <= 0 || height <= 0)
		return;

	if (target.width.value > 0)
		width = std::min(width, target.width.value);
	if (target.height.value > 0)
		height = std::min(height, target.height.value);

	display.draw_rect(x, y, width, height, color);
}
