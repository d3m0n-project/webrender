#include "../../webrender.hpp"
#include "text.hpp"

void render_a(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target)
{
	// TODO: navigation when clicking link
	ElementBox box=text_element_box(display, element, parent.get(), target);
	string text=element_text_content(element);
	display.draw_text_at(
		box.x,
		box.y,
		element_attribute_int(element,"font-size",16),
		text.c_str(),
		element_attribute_color(element,"color",ElementColor(0xff2459c4u,true)).argb
	);
}
