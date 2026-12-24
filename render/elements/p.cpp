#include "../../webrender.hpp"
#include "text.hpp"

void render_p(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target, int flow_y)
{
	ElementBox box = text_element_box(display, element, parent.get(), target);
	if (flow_y >= 0 && !element.hasAttribute("y"))
		box.y = flow_y;
	int size = element_attribute_int(element, "font-size", 16);
	string text = element_text_content(element);
	display.draw_text_at(
		box.x,
		box.y,
		size,
		text.c_str(),
		element_text_color(element)
	);
}
