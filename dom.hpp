#pragma once

#ifdef STANDALONE_TEST
	#include <memory>
	#include <vector>
	#include <string>
	#include <map>
	#include <algorithm>
	#include <functional>

	using namespace std;
#else
	#include "types.h"
	#include "string.hpp"
	#include "runtime/vector.hpp"
	#include "runtime/functional.hpp"
#endif

class DOMNode;
class DomDocument;

using DOMNodePtr = shared_ptr<DOMNode>;

// base dom
class DOMNode : public enable_shared_from_this<DOMNode> {
public:
	using AttributeMap = map<string, string>;

	weak_ptr<DOMNode>					parent;
	vector<DOMNodePtr>					children;
	string								namespaceURI;
	DomDocument*						ownerDocument = nullptr;

	virtual								string nodeType() const = 0;
	virtual								~DOMNode() = default;

	// tree operations
	void								appendChild(const DOMNodePtr& child);
	void								removeChild(DOMNode* child);
	void								insertBefore(const DOMNodePtr& newChild, DOMNode* refChild);
	void								replaceChild(const DOMNodePtr& newChild, DOMNode* oldChild);

	// query helpers
	virtual DOMNodePtr					getElementById(const string& id) const;
	virtual vector<DOMNodePtr>			getElementsByTagName(const string& tag) const;
	virtual vector<DOMNodePtr>			getElementsByClassName(const string& className) const;
};

class DomWindow {
public:
	struct WindowInfo {
		string							title;
		string							language;
		string							base_url;
		string							base_target;
		map<string, string>				metadata;
		vector<string>					links;
		vector<string>					stylesheets;
		vector<string>					inline_styles;
		vector<string>					scripts;
	};
	unique_ptr<DomDocument>				document;
	WindowInfo							info;
	DomWindow();
	~DomWindow();
};

class DomDocument : public DOMNode {
public:
	shared_ptr<class DocumentTypeNode>	doctype;
	shared_ptr<class ElementNode>		documentElement; // <html>
	DomDocument();
	string nodeType() const override { return "Document"; }
};

class DocumentTypeNode : public DOMNode {
public:
	string	name, publicId, systemId;
	DocumentTypeNode(const string& n, const string& pub, const string& sys);
	string	nodeType() const override { return "DocumentType"; }
};


class DocumentFragment : public DOMNode {
public:
	DocumentFragment();	string nodeType() const override { return "DocumentFragment"; }
};

class ElementNode : public DOMNode {
public:
	string				tagName;
	AttributeMap		attributes;
	ElementNode(const string& tag, const string& ns = "http://www.w3.org/1999/xhtml");
	string				nodeType() const override { return "Element"; }
	string				getAttribute(const string& name) const;
	void				setAttribute(const string& name, const string& value);
	bool				hasAttribute(const string& name) const;
};

class HTMLElement : public ElementNode {
public:
	HTMLElement(const string& tag);
};
class GenericHTMLElement : public HTMLElement {
public:
	GenericHTMLElement(const string& tag);
};
class HtmlHtmlElement : public HTMLElement {
public:
	HtmlHtmlElement();
};
class HtmlHeadElement : public HTMLElement {
public:
	HtmlHeadElement();
};
class HtmlBodyElement : public HTMLElement {
public:
	HtmlBodyElement();
};

// SVG and MathML elements
class SVGElement : public ElementNode {
public:
	SVGElement(const string& tag);
};
class MathMLElement : public ElementNode {
public:
	MathMLElement(const string& tag);
};

// text node
class TextNode : public DOMNode {
public:
	string		text;
	TextNode(const string& t);
	string		nodeType() const override { return "Text"; }
};

// comments
class CommentNode : public DOMNode {
public:
	string comment;
	CommentNode(const string& c);
	string nodeType() const override { return "Comment"; }
};


class ProcessingInstructionNode : public DOMNode {
public:
	string		target;
	string		data;
	ProcessingInstructionNode(const string& t, const string& d);
	string		nodeType() const override { return "ProcessingInstruction"; }
};

inline void DOMNode::appendChild(const DOMNodePtr& child)
{
	if (child)
	{
		child->parent = shared_from_this();
		children.push_back(child);
	}
}
inline void DOMNode::removeChild(DOMNode* child)
{
	if (!child)
		return;

	auto it = remove_if(children.begin(), children.end(), [child](const DOMNodePtr& ptr) { return ptr.get() == child; });
	if (it != children.end())
	{
		(*it)->parent.reset();
		children.erase(it, children.end());
	}
}
inline void DOMNode::insertBefore(const DOMNodePtr& newChild, DOMNode* refChild)
{
	if (!newChild)
		return;

	auto it = find_if(children.begin(), children.end(), [refChild](const DOMNodePtr& ptr) { return ptr.get() == refChild; });
	if (it != children.end())
	{
		newChild->parent = shared_from_this();
		children.insert(it, newChild);
	}
	else
		appendChild(newChild);
}
inline void DOMNode::replaceChild(const DOMNodePtr& newChild, DOMNode* oldChild)
{
	if (!newChild || !oldChild) return;
	auto it = find_if(children.begin(), children.end(), [oldChild](const DOMNodePtr& ptr) { return ptr.get() == oldChild; });
	if (it != children.end())
	{
		newChild->parent = shared_from_this();
		(*it)->parent.reset();
		*it = newChild;
	}
}

inline DOMNodePtr DOMNode::getElementById(const string& id) const
{
	for (const auto& child : children) {
		if (auto elem = dynamic_pointer_cast<const ElementNode>(child))
		{
			auto it = elem->attributes.find("id");
			if (it != elem->attributes.end() && it->second == id)
				return child;
		}
		auto found = child->getElementById(id);
		if (found)
			return found;
	}
	return (DOMNodePtr)nullptr;
}

inline vector<DOMNodePtr> DOMNode::getElementsByTagName(const string& tag) const
{
	vector<DOMNodePtr> result;
	for (const auto& child : children)
	{
		if (auto elem = dynamic_pointer_cast<const ElementNode>(child))
		{
			if (elem->tagName == tag)
				result.push_back(child);
		}
		auto sub = child->getElementsByTagName(tag);
		result.insert(result.end(), sub.begin(), sub.end());
	}
	return result;
}

inline vector<DOMNodePtr> DOMNode::getElementsByClassName(const string& className) const
{
	vector<DOMNodePtr> result;
	for (const auto& child : children)
	{
		if (auto elem = dynamic_pointer_cast<const ElementNode>(child))
		{
			auto it = elem->attributes.find("class");
			if (it != elem->attributes.end())
			{
				string classes = it->second;
				size_t pos = 0;
				while ((pos = classes.find(className)) != string::npos)
				{
					bool before = (pos == 0) || (classes[pos-1] == ' ');
					bool after = (pos + className.size() == classes.size()) || (classes[pos + className.size()] == ' ');
					if (before && after)
					{
						result.push_back(child);
						break;
					}
					classes = classes.substr(pos + className.size());
				}
			}
		}
		auto sub = child->getElementsByClassName(className);
		result.insert(result.end(), sub.begin(), sub.end());
	}
	return result;
}

inline DocumentTypeNode::DocumentTypeNode(const string& n, const string& pub, const string& sys) : name(n), publicId(pub), systemId(sys) {}
inline DocumentFragment::DocumentFragment() {}
inline ElementNode::ElementNode(const string& tag, const string& ns) : tagName(tag) { namespaceURI = ns; }
inline string ElementNode::getAttribute(const string& name) const
{
	auto it = attributes.find(name);
	return it != attributes.end() ? it->second : "";
}
inline void ElementNode::setAttribute(const string& name, const string& value)
{
	attributes[name] = value;
}
inline bool ElementNode::hasAttribute(const string& name) const
{
	return attributes.find(name) != attributes.end();
}
inline HTMLElement::HTMLElement(const string& tag) : ElementNode(tag, "http://www.w3.org/1999/xhtml") {}
inline GenericHTMLElement::GenericHTMLElement(const string& tag) : HTMLElement(tag) {}
inline HtmlHtmlElement::HtmlHtmlElement() : HTMLElement("html") {}
inline HtmlHeadElement::HtmlHeadElement() : HTMLElement("head") {}
inline HtmlBodyElement::HtmlBodyElement() : HTMLElement("body") {}
inline SVGElement::SVGElement(const string& tag) : ElementNode(tag, "http://www.w3.org/2000/svg") {}
inline MathMLElement::MathMLElement(const string& tag) : ElementNode(tag, "http://www.w3.org/1998/Math/MathML") {}
inline TextNode::TextNode(const string& t) : text(t) {}
inline CommentNode::CommentNode(const string& c) : comment(c) {}
inline ProcessingInstructionNode::ProcessingInstructionNode(const string& t, const string& d) : target(t), data(d) {}

// Window and Document constructors
inline DomWindow::DomWindow() : document(make_unique<DomDocument>()) {}
inline DomWindow::~DomWindow() = default;
inline DomDocument::DomDocument() {}
