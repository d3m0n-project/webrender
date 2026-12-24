#include "webrender.hpp"
#ifdef STANDALONE_TEST
#include <strings.h>
#else
#include "stdlib.h"
#endif

static string node_text(const DOMNode &node)
{
	string result;
	for (const auto &child : node.children)
	{
		if (auto text = dynamic_pointer_cast<TextNode>(child))		result += text->text;
		else														result += node_text(*child);
	}
	return result;
}

static void collect_head_info(const shared_ptr<DOMNode> &node, DomWindow::WindowInfo &info)
{
	if (!node)
		return;

	if (auto element = dynamic_pointer_cast<ElementNode>(node))
	{
		const string &tag = element->tagName;
		if (!strcasecmp(tag.c_str(), "html"))			info.language = element->getAttribute("lang");
		else if (!strcasecmp(tag.c_str(), "title"))		info.title = node_text(*element);
		else if (!strcasecmp(tag.c_str(), "base")) {	info.base_url = element->getAttribute("href"); info.base_target = element->getAttribute("target"); }
		else if (!strcasecmp(tag.c_str(), "meta"))
		{
			string key = element->getAttribute("name");
			if (key.empty())							key = element->getAttribute("http-equiv");
			if (key.empty())							key = "charset";

			string value = element->getAttribute("content");
			if (key == "charset")						value = element->getAttribute("charset");
			info.metadata[key] = value;
		}
		else if (!strcasecmp(tag.c_str(), "link"))
		{
			string href = element->getAttribute("href");
			info.links.push_back(href);
			if (element->getAttribute("rel").find("stylesheet") != string::npos)
				info.stylesheets.push_back(href);
		}
		else if (!strcasecmp(tag.c_str(), "style"))		info.inline_styles.push_back(node_text(*element));
		else if (!strcasecmp(tag.c_str(), "script"))
		{
			string src = element->getAttribute("src");
			info.scripts.push_back(src.empty() ? node_text(*element) : src);
		}
	}
	for (const auto &child : node->children)
		collect_head_info(child, info);
}

#ifdef STANDALONE_TEST
	#include "standalone/dependencies.hpp"
#endif

WebRender::WebRender(Rect *target
	#ifdef STANDALONE_TEST
		
	#else
		, Display *display
	#endif
	)
{
	this->dom = make_shared<DomDocument>();
	this->target = target;
	#ifndef STANDALONE_TEST
	this->display = display;
	#endif
	printf("Initialized WebRender\n");
}

WebRender::~WebRender()
{
	printf("Destroyed WebRender\n");
}

int WebRender::load(const char *text)
{
	// parse HTML and build DOM tree
	this->dom = parse_html(text);
	if (!this->dom)
	{
		printf("HTML parsing failed.\n");
		return 1;
	}
	this->window_info = DomWindow::WindowInfo();
	collect_head_info(this->dom, this->window_info);

	// printf("DOM tree:\n");
	// display_dom_tree(this->dom, 0);
	printf("Parsed html successfully!\n");
	return 0;
}
