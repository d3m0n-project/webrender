#include "stdlib.h"
#include "webrender.hpp"
#include "helpers.hpp"

void WebRender::render(void)
{
	if (this->dom && this->target)
		this->_render(nullptr, this->dom, 0, *this->target);

	this->display.present();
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
			render_div(this->display, parent, *elem, target);

		for (const auto &child : node->children)
			this->_render(node, child, depth + 1, target);
		return;
	}
	for (const auto &child : node->children)
		this->_render(node, child, depth + 1, target);
}
