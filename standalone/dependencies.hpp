#pragma once

#ifdef STANDALONE_TEST
#include <string>
using namespace std;

/*
   Note that this header is only used for debug purposes, linked only when compiling the renderer alone, without d3m0n_os.
   Otherwise d3m0n_os's sdk might just automatically build&link this Web Renderer into the sdk.
   Point, Size, Color and Rect are placeholders.
 */

class Point
{
public:
    int x;
    int y;

    Point(): x(0), y(0) {}
};

class Size
{
public:
    int value;

    Size(): value(0) {}

    int		get(void) { return this->value; }
};

class Color
{
public:
    int r;
    int g;
    int b;

    Color(): r(0), g(0), b(0) {}
};

class Rect
{
public:
	int                 radius;
	Size				margin_top;
	Size				margin_left;
	Size				margin_right;
	Size				margin_bottom;
	Size				width;
	Size				height;
	string				name;
	bool				visible;
	bool				enabled;
	Point				location;
	Point				computed_location;
	int					computed_width;
	int					computed_height;
	Color				color;
	Color				bg_color;

	Rect() : radius(0) {}

	void	draw(void);
};

#endif
