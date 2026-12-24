#include "webrender.hpp"
#include "../rendering_helpers.hpp"

void render_div(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target)
{
	const double viewport_width = target.width.get() > 0 ? target.width.get() : display.w;
	const double viewport_height = target.height.get() > 0 ? target.height.get() : display.h;
	ElementBox box = element_box(element, parent.get(), static_cast<int>(viewport_width), static_cast<int>(viewport_height), 80, 40, target.location.x, target.location.y);
	int x = box.x, y = box.y, width = box.width, height = box.height;
	uint32_t color = element_attribute_color(element, "color", ElementColor(0xff3366ccu, true)).argb;

	if (width <= 0 || height <= 0)
		return;

	if (target.width.get() > 0)
		width = min(width, static_cast<int>(target.width.get()));
	if (target.height.get() > 0)
		height = min(height, static_cast<int>(target.height.get()));

	display.draw_rect(x, y, width, height, color);
}
