#pragma once

#include "DOM/dom.hpp"

#ifdef STANDALONE_TEST
    #include <string>
    #include "standalone/dependencies.hpp"
    using namespace std;
#else
    #include "string.hpp"
    #include "app.hpp"
#endif

#ifndef DEBUG
#define DEBUG   0
#endif


// Forward declarations for parser and display
std::shared_ptr<DOMNode> parse_html(const char* text);
void display_dom_tree(const std::shared_ptr<DOMNode>& node, int depth = 0);

class WebRenderer
{
private:
public:
	WebRenderer();
	~WebRenderer();

	int	load(const char *text, Rect &target);
};
