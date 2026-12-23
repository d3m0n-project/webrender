#include "../../webrender.hpp"
#include "text.hpp"

void render_heading(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target)
{
	int level = (element.tagName.size() > 1)?element.tagName[1]-'0':1;
	int size = element_attribute_int(element,"font-size", std::max(12,32-(level - 1) * 3));
	ElementBox box = text_element_box(display, element, parent.get(), target);
	string text = element_text_content(element);
	display.draw_text_at(
		box.x,
		box.y,
		size,
		text.c_str(),
		element_text_color(element)
	);
}
