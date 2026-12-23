#include "../../webrender.hpp"
#include "text.hpp"

void render_label(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target)
{
	ElementBox box = text_element_box(display, element, parent.get(), target);
	string text = element_text_content(element);
	display.draw_text_at(
		box.x,
		box.y,
		element_attribute_int(element, "font-size", 16),
		text.c_str(),
		element_text_color(element)
	);
}
