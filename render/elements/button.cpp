#include "../../webrender.hpp"
#include "text.hpp"

void render_button(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target)
{
	ElementBox box = text_element_box(display, element, parent.get(), target, 120, 32);

	display.draw_rounded_rect(
		box.x,
		box.y,
		box.width,
		box.height,
		4,
		element_attribute_color(element,"background-color",ElementColor(0xffdddddd,true)).argb
	);
	string text = element_text_content(element);
	display.draw_text_at(
		box.x + 8,
		box.y + 8,
		element_attribute_int(element,"font-size",16),
		text.c_str(),
		element_text_color(element)
	);
}
