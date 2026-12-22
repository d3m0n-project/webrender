#include "webrender.hpp"

#ifdef STANDALONE_TEST
	#include "standalone/dependencies.hpp"
#endif

WebRender::WebRender(Rect *target)
{
	this->dom = make_shared<DomDocument>();
	this->target = target;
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

	// printf("DOM tree:\n");
	// display_dom_tree(this->dom, 0);
	printf("Parsed html successfully!\n");
	return 0;
}
