#pragma once

#include "string.hpp"
#include "DOM/dom.hpp"
#include "app.hpp"


class WebRenderer
{
private:
public:
	WebRenderer();
	~WebRenderer();

	int	load(string text, Rect &target);
};
