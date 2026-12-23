#ifdef STANDALONE_TEST

#include "webrender.hpp"
#include "stdio.h"
#include <stdexcept>
#include <fstream>
#include <sstream>
#include "dependencies.hpp"

#define ERR(n)  {fprintf(stderr, "\033[31mERROR\033[0m: %s\n", n); return 1;}

string readFile(const std::string& path)
{
	ifstream file(path);
	if (!file.is_open())
		throw runtime_error("Failed to open file: " + path);

	stringstream buffer;
	buffer << file.rdbuf();

	return buffer.str();
}

int main(int argc, char **argv)
{
	if (argc != 2)
		ERR("Usage: webrender file.html");

	const char *file_path = argv[1];
	printf("Rendering %s\n", file_path);
	Rect canva;
	canva.width.value = 800;
	canva.height.value = 600;
	WebRender renderer(&canva);
	if (renderer.load(readFile(file_path).c_str()))
		return 1;

	DomWindow::WindowInfo w_info = renderer.get_website_information();
	printf("drawing window: '%s' lang: '%s'\n", w_info.title.c_str(), w_info.language.c_str());
	renderer.render();
	while (renderer.process_events())
		SDL_Delay(16);

	return 0;
}


#endif
