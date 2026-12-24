#pragma once

#include "dom.hpp"


#ifdef STANDALONE_TEST
	#include "standalone/display.hpp"
	#include <memory>
	#include <string>
	#include "standalone/dependencies.hpp"
	using namespace std;
#else
	#include "string.hpp"
	#include "types.h"
	#include "app/graphics.hpp"
	#include "runtime/functional.hpp"
	#include "app/size.hpp"
	#include "app/point.hpp"
	#include "app/color.hpp"
	#define WEBRENDER_SDK 1
	#include "dom.hpp"
#endif

class Rect;
#ifndef STANDALONE_TEST
	#include "app/controls/Rect.hpp"
#endif

void	render_div(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target);
void	render_p(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target, int flow_y = -1);
void	render_heading(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target);
void	render_span(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target);
void	render_label(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target);
void	render_button(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target);
void	render_a(Display &display, const shared_ptr<DOMNode> &parent, const ElementNode &element, Rect &target);
bool	handle_general_attributes(const ElementNode &element);

#ifndef DEBUG
#define DEBUG   0
#endif


shared_ptr<DOMNode>		parse_html(const char* text);
void					display_dom_tree(const shared_ptr<DOMNode>& node, int depth = 0);

class WebRender
{
private:
	shared_ptr<DOMNode>		dom;
	Rect					*target;
	DomWindow::WindowInfo	window_info;
	#ifdef STANDALONE_TEST
	Display					display;
	#else
	Display					*display;
#endif

	void	_render(const shared_ptr<DOMNode> &parent, const shared_ptr<DOMNode> &node, int depth, Rect &target, map<const DOMNode *, int> &block_flow_y);
public:
	WebRender(Rect *target
		#ifdef STANDALONE_TEST
			
		#else
			, Display *display
		#endif
	);
	~WebRender();
	void	set_target(Rect *value) { target = value; }

	int		load(const char *text);
	void	render(void);
	const DomWindow::WindowInfo	&get_website_information(void) const { return this->window_info; }
#ifdef STANDALONE_TEST
	bool	process_events() { return this->display.process_events(); }
#endif
	Display &get_display(void)
	{
		#ifdef STANDALONE_TEST
			return this->display;
		#else
			return *this->display;
		#endif
	}
};
