#include "webrenderer.hpp"

#ifdef STANDALONE_TEST
	#include "standalone/dependencies.hpp"
#endif

WebRenderer::WebRenderer()
{
	printf("Initialized WebRenderer\n");
}

WebRenderer::~WebRenderer()
{
	printf("Destroyed WebRenderer\n");
}

int WebRenderer::load(const char *text, Rect &target)
{
	(void)target;
	// parse HTML and build DOM tree
	auto dom = parse_html(text);
	if (!dom)
	{
		printf("HTML parsing failed.\n");
		return 1;
	}

	printf("DOM tree:\n");
	display_dom_tree(dom, 0);
	return 0;
}
