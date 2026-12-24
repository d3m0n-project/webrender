#include "stdlib.h"
#include "webrender.hpp"
#include "rendering_helpers.hpp"
#include "elements/text.hpp"

void WebRender::render(void)
{
	#ifdef STANDALONE_TEST
	this->display.set_title(this->window_info.title.c_str());
	#endif
	if (this->dom && this->target)
	{
		map<const DOMNode *, int> block_flow_y;
		this->_render(shared_ptr<DOMNode>(), this->dom, 0, *this->target, block_flow_y);
	}

	#ifdef STANDALONE_TEST
	this->display.present();
	#endif
}

void WebRender::_render(const shared_ptr<DOMNode> &parent, const shared_ptr<DOMNode> &node, int depth, Rect &target, map<const DOMNode *, int> &block_flow_y)
{
	if (!node)
		return;

	if (auto elem = dynamic_pointer_cast<ElementNode>(node))
	{
		if (!handle_general_attributes(*elem))
			return;

		const char *elem_name = elem->tagName.c_str();
		if (!strcasecmp(elem_name, "div"))
			render_div(this->get_display(), parent, *elem, target);
		else if (!strcasecmp(elem_name, "p"))
		{
			Display &display = this->get_display();
			string text = element_text_content(*elem);
			int font_size = element_attribute_int(*elem, "font-size", 16);
			int line_count = 1;
			for (int i = 0; text[i]; ++i)
				if (text[i] == '\n') ++line_count;
			int flow_y = target.location.y + 8;
			auto flow = block_flow_y.find(parent.get());
			if (flow != block_flow_y.end()) flow_y = flow->second;
			render_p(display, parent, *elem, target, flow_y);
			ElementBox box = text_element_box(display, *elem, parent.get(), target);
			int top = elem->hasAttribute("y") ? box.y : flow_y;
			block_flow_y[parent.get()] = top + font_size * 2 * line_count + 16;
		}
		else if (!strncasecmp(elem_name, "h", 1) && elem_name[1] >= '1' && elem_name[1] <= '6' && elem_name[2] == '\0')
			render_heading(this->get_display(), parent, *elem, target);
		else if (!strcasecmp(elem_name, "span"))
			render_span(this->get_display(), parent, *elem, target);
		else if (!strcasecmp(elem_name, "label"))
			render_label(this->get_display(), parent, *elem, target);
		else if (!strcasecmp(elem_name, "button"))
			render_button(this->get_display(), parent, *elem, target);
		else if (!strcasecmp(elem_name, "a"))
			render_a(this->get_display(), parent, *elem, target);

		for (const auto &child : node->children)
			this->_render(node, child, depth + 1, target, block_flow_y);
		return;
	}
	for (const auto &child : node->children)
		this->_render(node, child, depth + 1, target, block_flow_y);
}
