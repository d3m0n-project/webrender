#include "../webrenderer.hpp"

#ifdef STANDALONE_TEST
	#include <cctype>
	#include <cstdio>
	#include <cstring>
	#include <map>
	#include <memory>
	#include <string>
	#include <vector>
	using namespace std;
#else
	#include "types.h"
	#include "string.hpp"
	#include "runtime/vector.hpp"
#endif

// elements.cpp
bool	is_self_closing_element(const char *name);

static void skip_space(const char *text, size_t &i)
{
	while (text[i] && isspace(text[i]))
		++i;
}

static string parse_name(const char *text, size_t &i)
{
	size_t start = i;
	while (text[i] && (isalnum(text[i]) || text[i] == '-' || text[i] == '_' || text[i] == ':'))
		++i;

	return string(text + start, i - start);
}

static string parse_attr_value(const char *text, size_t &i)
{
	skip_space(text, i);
	if (text[i] == '\"' || text[i] == '\'')
	{
		char quote = text[i++];
		size_t start = i;
		while (text[i] && text[i] != quote)
			++i;

		string val(text + start, i - start);
		if (text[i] == quote)
			++i;

		return val;
	}
	else
	{
		size_t start = i;
		while (text[i] && !isspace(text[i]) && text[i] != '>' && text[i] != '/')
			++i;

		return string(text + start, i - start);
	}
}

shared_ptr<DOMNode>	 parse_html(const char *text);
void					display_dom_tree(const shared_ptr<DOMNode> &node, int depth);

struct ParserState
{
	const char					*text;
	size_t						i;
	vector<shared_ptr<DOMNode>> stack;
	shared_ptr<DomDocument>		document;
	string						error;
};

static void set_parent(const shared_ptr<DOMNode> &parent, const shared_ptr<DOMNode> &child)
{
	if (parent && child)
		parent->appendChild(child);
}

static void parse_error(ParserState &state, const string &msg)
{
	if (state.error.empty())
		state.error = msg;
}

static void parse_comment(ParserState &state)
{
	size_t &i = state.i;
	const char *text = state.text;
	i += 4; // skip <!--
	size_t start = i;
	while (text[i] && !(text[i] == '-' && text[i + 1] == '-' && text[i + 2] == '>'))
		++i;

	string comment(text + start, i - start);
	if (text[i])
		i += 3;

	auto node = make_shared<CommentNode>(comment);
	set_parent(state.stack.back(), node);
}

static void parse_doctype(ParserState &state)
{
	size_t &i = state.i;
	const char *text = state.text;
	i += 9; // skip <!DOCTYPE
	skip_space(text, i);
	string name = parse_name(text, i);
	skip_space(text, i);
	string pub, sys;
	if (strncmp(text + i, "PUBLIC", 6) == 0)
	{
		i += 6;
		skip_space(text, i);
		pub = parse_attr_value(text, i);
	}
	if (strncmp(text + i, "SYSTEM", 6) == 0)
	{
		i += 6;
		skip_space(text, i);
		sys = parse_attr_value(text, i);
	}
	while (text[i] && text[i] != '>')
		++i;

	if (text[i] == '>')
		++i;

	auto node = make_shared<DocumentTypeNode>(name, pub, sys);
	set_parent(state.stack.back(), node);
	state.document->doctype = dynamic_pointer_cast<DocumentTypeNode>(node);
}

static void parse_text(ParserState &state)
{
	size_t &i = state.i;
	const char *text = state.text;
	size_t start = i;
	while (text[i] && text[i] != '<')
		++i;

	if (i > start)
	{
		string t(text + start, i - start);
		auto node = make_shared<TextNode>(t);
		set_parent(state.stack.back(), node);
	}
}

static void parse_element(ParserState &state)
{
	size_t &i = state.i;
	const char *text = state.text;
	++i; // skip <
	string tag = parse_name(text, i);
	auto elem = make_shared<GenericHTMLElement>(tag);
	skip_space(text, i);

	// parse attributes
	while (text[i] && text[i] != '>' && text[i] != '/')
	{
		string attr = parse_name(text, i);
		skip_space(text, i);
		string val;
		if (text[i] == '=')
		{
			++i;
			val = parse_attr_value(text, i);
		}

		elem->setAttribute(attr, val);
		skip_space(text, i);
	}

	bool isSelfClosing = false;
	if (text[i] == '/' || is_self_closing_element(tag.c_str()))
	{
		isSelfClosing = true;
		++i;
	}
	if (text[i] == '>')
		++i;

	set_parent(state.stack.back(), elem);
	if (!isSelfClosing && strcasecmp(tag.c_str(), "!--") != 0)
	{
		state.stack.push_back(elem);
		// parse children
		while (text[i])
		{
			skip_space(text, i);
			if (text[i] == '<' && text[i + 1] == '/')
			{
				i += 2;
				string endTag = parse_name(text, i);
				skip_space(text, i);
				if (text[i] == '>')
					++i;

				if (strcasecmp(endTag.c_str(), tag.c_str()) != 0)
					parse_error(state, "Mismatched end tag: expected </" + tag + ">, got </" + endTag + ">");
				break;
			}
			else if (text[i] == '<' && text[i + 1] == '!')
			{
				if (strncmp(text + i, "<!--", 4) == 0)
					parse_comment(state);
				else if (strncasecmp(text + i, "<!DOCTYPE", 9) == 0)
					parse_doctype(state);
				else
					++i;
			}
			else if (text[i] == '<')
				parse_element(state);
			else
				parse_text(state);
		}
		state.stack.pop_back();
	}
}

shared_ptr<DOMNode> parse_html(const char *text)
{
	ParserState state{text, 0, {}, make_shared<DomDocument>(), ""};
	auto root = make_shared<HtmlHtmlElement>();
	state.document->documentElement = root;
	state.stack.push_back(state.document);
	set_parent(state.document, root);
	state.stack.push_back(root);
	while (text[state.i])
	{
		skip_space(text, state.i);
		if (text[state.i] == '\0')
			break;

		if (text[state.i] == '<' && text[state.i + 1] == '!')
		{
			if (strncmp(text + state.i, "<!--", 4) == 0)
				parse_comment(state);
			else if (strncasecmp(text + state.i, "<!DOCTYPE", 9) == 0)
				parse_doctype(state);
			else
				++state.i;
		}
		else if (text[state.i] == '<')
			parse_element(state);
		else
			parse_text(state);
	}

	if (!state.error.empty())
		printf("Parse error: %s\n", state.error.c_str());
	return state.document;
}

void    display_dom_tree(const shared_ptr<DOMNode> &node, int depth)
{
	if (!node)
		return;

	string indent(depth * 2, ' ');
	string type = node->nodeType();
	if (type == "Element")
	{
		auto elem = dynamic_pointer_cast<ElementNode>(node);
		printf("%s<%s", indent.c_str(), elem->tagName.c_str());
		for (const auto &[k, v] : elem->attributes)
			printf(" %s=\"%s\"", k.c_str(), v.c_str());

		printf(">\n");
		for (const auto &child : node->children)
			display_dom_tree(child, depth + 1);
		printf("%s</%s>\n", indent.c_str(), elem->tagName.c_str());
	}
	else if (type == "Text")
	{
		auto txt = dynamic_pointer_cast<TextNode>(node);
		printf("%s\"%s\"\n", indent.c_str(), txt->text.c_str());
	}
	else if (type == "Comment")
	{
		auto cmt = dynamic_pointer_cast<CommentNode>(node);
		printf("%s<!-- %s -->\n", indent.c_str(), cmt->comment.c_str());
	}
	else if (type == "DocumentType")
	{
		auto dt = dynamic_pointer_cast<DocumentTypeNode>(node);
		printf("%s<!DOCTYPE %s>\n", indent.c_str(), dt->name.c_str());
	}
	else if (type == "Document")
	{
		printf("%s[Document]\n", indent.c_str());
		for (const auto &child : node->children)
			display_dom_tree(child, depth + 1);
	}
	else
	{
		printf("%s[%s]\n", indent.c_str(), type.c_str());
		for (const auto &child : node->children)
			display_dom_tree(child, depth + 1);
	}
}
