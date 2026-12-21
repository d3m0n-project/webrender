#pragma once

#include "dom.hpp"
#include <memory>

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


shared_ptr<DOMNode>		parse_html(const char* text);
void					display_dom_tree(const shared_ptr<DOMNode>& node, int depth = 0);

class WebRender
{
private:
	shared_ptr<DOMNode>		dom;

	void	_render(const shared_ptr<DOMNode> &node, int depth, Rect &target);
public:
	WebRender();
	~WebRender();

	int		load(const char *text, Rect &target);
	void	render(Rect &target);
};
