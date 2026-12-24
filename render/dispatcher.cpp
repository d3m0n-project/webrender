#include "stdlib.h"
#include "webrender.hpp"
#include "rendering_helpers.hpp"

void WebRender::render(void)
{
	#ifdef STANDALONE_TEST
	this->display.set_title(this->window_info.title.c_str());
	#endif
	if (this->dom && this->target)
		this->_render(shared_ptr<DOMNode>(), this->dom, 0, *this->target);

	#ifdef STANDALONE_TEST
	this->display.present();
	#endif
}

void WebRender::_render(const shared_ptr<DOMNode> &parent, const shared_ptr<DOMNode> &node, int depth, Rect &target)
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
			render_p(this->get_display(), parent, *elem, target);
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
			this->_render(node, child, depth + 1, target);
		return;
	}
	for (const auto &child : node->children)
		this->_render(node, child, depth + 1, target);
}
