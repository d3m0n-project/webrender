#include "webrender.hpp"

#ifdef STANDALONE_TEST
	#include "standalone/dependencies.hpp"
#endif

WebRender::WebRender()
{
	this->dom = make_shared<DomDocument>();
	printf("Initialized WebRender\n");
}

WebRender::~WebRender()
{
	printf("Destroyed WebRender\n");
}

int WebRender::load(const char *text, Rect &target)
{
	(void)target;
	// parse HTML and build DOM tree
	this->dom = parse_html(text);
	if (!this->dom)
	{
		printf("HTML parsing failed.\n");
		return 1;
	}

	// printf("DOM tree:\n");
	// display_dom_tree(this->dom, 0);
	printf("Parsed html successfully!\n");
	return 0;
}
