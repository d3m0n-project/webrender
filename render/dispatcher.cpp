#include "dom.hpp"
#include "webrender.hpp"

void	WebRender::render(Rect &target)
{
	this->_render(, this->dom, 0, target);
}

extern void	dispatch_element(const ElementNode &node);

void	WebRender::_render(const shared_ptr<DOMNode> &parent, const shared_ptr<DOMNode> &node, int depth)
{
	(void)target;
	if (!node)
		return;

	string type = node->nodeType();
	if (type == "Element")
	{
		auto elem = dynamic_pointer_cast<ElementNode>(node);
		printf("<%s", elem->tagName.c_str());
		for (const auto &[k, v] : elem->attributes)
			printf(" %s=\"%s\"", k.c_str(), v.c_str());

		dispatch_element(elem);

		printf(">\n");
		for (const auto &child : node->children)
			this->_render(node, child, depth + 1, target);
		printf("</%s>\n", elem->tagName.c_str());
	}
	else if (type == "Text")
	{
		auto txt = dynamic_pointer_cast<TextNode>(node);
		printf("\"%s\"\n", txt->text.c_str());
	}
	else if (type == "Comment")
	{
		auto cmt = dynamic_pointer_cast<CommentNode>(node);
		printf("<!-- %s -->\n", cmt->comment.c_str());
	}
	else if (type == "DocumentType")
	{
		auto dt = dynamic_pointer_cast<DocumentTypeNode>(node);
		printf("<!DOCTYPE %s>\n", dt->name.c_str());
	}
	else if (type == "Document")
	{
		printf("[Document]\n");
		for (const auto &child : node->children)
			this->_render(node, child, depth + 1, target);
	}
	else
	{
		printf("[%s]\n", type.c_str());
		for (const auto &child : node->children)
			this->_render(node, child, depth + 1, target);
	}
}
