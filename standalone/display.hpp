#pragma once

#ifdef STANDALONE_TEST

#define CL_TARGET_OPENCL_VERSION 300
#include <CL/cl.h>
#include <SDL.h>
#include <cstdint>
#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>


class Display
{
private:
	cl_context context;
	cl_command_queue queue;
	cl_program program;
	cl_kernel fill_kernel;
	cl_mem pixels;
	std::vector<uint32_t> host_pixels;
	std::vector<uint32_t> device_pixels;
	SDL_Window *window;
	SDL_Renderer *renderer;
	SDL_Texture *texture;

	static void check(cl_int status, const char *what)
	{
		if (status != CL_SUCCESS)
			throw std::runtime_error(std::string(what) + " (OpenCL error " + std::to_string(status) + ")");
	}

	void fill(int x, int y, int width, int height, uint32_t color, bool rounded, int radius)
	{
		if (width <= 0 || height <= 0)
			return;
		cl_int status = clSetKernelArg(fill_kernel, 0, sizeof(pixels), &pixels);
		check(status, "Could not set OpenCL framebuffer");
		cl_int args[] = {w, h, x, y, width, height, static_cast<cl_int>(color), rounded ? 1 : 0, radius};
		for (cl_uint i = 0; i < 9; ++i)
			check(clSetKernelArg(fill_kernel, i + 1, sizeof(args[i]), &args[i]), "Could not set OpenCL shape arguments");
		size_t count = static_cast<size_t>(w) * h;
		check(clEnqueueNDRangeKernel(queue, fill_kernel, 1, nullptr, &count, nullptr, 0, nullptr, nullptr), "Could not draw OpenCL shape");
	}
	static const uint8_t *glyph(char c)
	{
		static const uint8_t blank[7] = {0,0,0,0,0,0,0};
		static const uint8_t question[7] = {14,17,1,2,4,0,4};
		static const uint8_t digits[10][7] = {
			{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},
			{31,16,16,30,1,1,30},{6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,2,12}};
		static const uint8_t letters[26][7] = {
			{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
			{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
			{17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
			{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
			{17,17,10,4,4,4,4},{31,1,2,4,8,16,31}};
		static const uint8_t punctuation[][7] = {{0,0,0,0,0,4,4},{0,4,4,4,0,4,4},{0,0,0,31,0,0,0},{0,0,0,0,0,12,12},{0,0,0,0,0,4,8},{0,0,0,0,0,0,4},{0,0,0,0,0,4,0}};
		if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
		if (c >= '0' && c <= '9') return digits[c - '0'];
		if (c >= 'A' && c <= 'Z') return letters[c - 'A'];
		switch (c) {
			case ' ': return blank;
			case '.': return punctuation[0]; case ':': return punctuation[1]; case '-': return punctuation[2];
			case ',': return punctuation[3]; case '?': return question; case '!': return punctuation[5]; case '_': return punctuation[6];
			case '/': { static const uint8_t slash[7]={1,1,2,4,8,16,16}; return slash; }
			case '(': { static const uint8_t left[7]={2,4,8,8,8,4,2}; return left; }
			case ')': { static const uint8_t right[7]={8,4,2,2,2,4,8}; return right; }
			default: return question;
		}
	}
	void upload_pixels()
	{
		check(clEnqueueWriteBuffer(queue, pixels, CL_FALSE, 0, device_pixels.size()*sizeof(uint32_t), device_pixels.data(), 0, nullptr, nullptr), "Could not update OpenCL framebuffer");
	}

public:
	int w;
	int h;

	Display(int width = 320, int height = 448) : context(nullptr), queue(nullptr), program(nullptr), fill_kernel(nullptr), pixels(nullptr), window(nullptr), renderer(nullptr), texture(nullptr), w(width), h(height)
	{
		if (w <= 0 || h <= 0)
			throw std::invalid_argument("Display dimensions must be positive");
		if (SDL_Init(SDL_INIT_VIDEO) != 0)
			throw std::runtime_error(std::string("Could not initialize SDL: ") + SDL_GetError());
		window = SDL_CreateWindow("WebRender", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, SDL_WINDOW_SHOWN);
		if (!window) throw std::runtime_error(std::string("Could not create window: ") + SDL_GetError());
		renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
		if (!renderer) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
		if (!renderer) throw std::runtime_error(std::string("Could not create renderer: ") + SDL_GetError());
		texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, w, h);
		if (!texture) throw std::runtime_error(std::string("Could not create texture: ") + SDL_GetError());
		cl_platform_id platform;
		cl_device_id device;
		cl_uint count = 0;
		check(clGetPlatformIDs(1, &platform, &count), "No OpenCL platform");
		check(clGetDeviceIDs(platform, CL_DEVICE_TYPE_ALL, 1, &device, &count), "No OpenCL device");
		cl_int status;
		context = clCreateContext(nullptr, 1, &device, nullptr, nullptr, &status);
		check(status, "Could not create OpenCL context");
		const cl_queue_properties queue_properties[] = {CL_QUEUE_PROPERTIES, 0, 0};
		queue = clCreateCommandQueueWithProperties(context, device, queue_properties, &status);
		check(status, "Could not create OpenCL queue");
		const char *source = "__kernel void fill(__global uint*p,int sw,int sh,int x,int y,int rw,int rh,uint c,int rounded,int rad){int i=get_global_id(0),px=i%sw,py=i/sw;if(px<x||py<y||px>=x+rw||py>=y+rh)return;if(rounded){int r=min(rad,min(rw,rh)/2);int cx=px<x+r?x+r:(px>=x+rw-r?x+rw-r-1:px);int cy=py<y+r?y+r:(py>=y+rh-r?y+rh-r-1:py);int dx=px-cx,dy=py-cy;if(dx*dx+dy*dy>r*r)return;}p[i]=c;}";
		program = clCreateProgramWithSource(context, 1, &source, nullptr, &status);
		check(status, "Could not create OpenCL program");
		status = clBuildProgram(program, 1, &device, nullptr, nullptr, nullptr);
		if (status != CL_SUCCESS) throw std::runtime_error("Could not build OpenCL shape kernel");
		fill_kernel = clCreateKernel(program, "fill", &status);
		check(status, "Could not create OpenCL shape kernel");
		host_pixels.resize(static_cast<size_t>(w) * h);
		device_pixels.resize(host_pixels.size());
		pixels = clCreateBuffer(context, CL_MEM_READ_WRITE | CL_MEM_COPY_HOST_PTR, device_pixels.size() * sizeof(uint32_t), device_pixels.data(), &status);
		check(status, "Could not create OpenCL framebuffer");
	}
	~Display() { if (pixels) clReleaseMemObject(pixels); if (fill_kernel) clReleaseKernel(fill_kernel); if (program) clReleaseProgram(program); if (queue) clReleaseCommandQueue(queue); if (context) clReleaseContext(context); if (texture) SDL_DestroyTexture(texture); if (renderer) SDL_DestroyRenderer(renderer); if (window) SDL_DestroyWindow(window); SDL_Quit(); }
	bool process_events() { SDL_Event event; while (SDL_PollEvent(&event)) if (event.type == SDL_QUIT || (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE)) return false; return true; }
	void set_title(const char *title) { if (window) SDL_SetWindowTitle(window, title ? title : "WebRender"); }
	void put_pixel(int x, int y, uint32_t color) { if (x >= 0 && y >= 0 && x < w && y < h) { device_pixels[static_cast<size_t>(y) * w + x] = color; upload_pixels(); } }
	uint32_t get_pixel(int x, int y) { if (x < 0 || y < 0 || x >= w || y >= h) return 0; check(clEnqueueReadBuffer(queue, pixels, CL_TRUE, (static_cast<size_t>(y) * w + x) * sizeof(uint32_t), sizeof(uint32_t), &device_pixels[static_cast<size_t>(y) * w + x], 0, nullptr, nullptr), "Could not read OpenCL pixel"); return device_pixels[static_cast<size_t>(y) * w + x]; }
	void draw_line(int x0, int y0, int x1, int y1, uint32_t color) { int dx = std::abs(x1-x0), sx=x0<x1?1:-1, dy=-std::abs(y1-y0), sy=y0<y1?1:-1, err=dx+dy; for (;;) { put_pixel(x0,y0,color); if (x0==x1 && y0==y1) break; int e2=2*err; if(e2>=dy){err+=dy;x0+=sx;} if(e2<=dx){err+=dx;y0+=sy;} } }
	void draw_hline(int x, int y, int width, uint32_t color) { draw_rect(x,y,width,1,color); }
	void draw_rect(int x, int y, int width, int height, uint32_t color) { fill(x, y, width, height, color, false, 0); }
	void draw_rounded_rect(int x, int y, int width, int height, int radius, uint32_t color) { fill(x, y, width, height, color, true, radius < 0 ? 0 : radius); }
	void draw_ellipse(int cx, int cy, int rx, int ry, uint32_t color, int filled) { if(rx<=0||ry<=0)return; for(int y=-ry;y<=ry;++y) for(int x=-rx;x<=rx;++x) { long long lhs=static_cast<long long>(x)*x*ry*ry+static_cast<long long>(y)*y*rx*rx, rhs=static_cast<long long>(rx)*rx*ry*ry; if((filled&&lhs<=rhs)||(!filled&&lhs<=rhs&&lhs+static_cast<long long>(rx)*ry*2>=rhs))put_pixel(cx+x,cy+y,color); } }
	int text_width(int font_size, const char *text, void *font = nullptr) { (void)font; if(!text)return 0; int scale=std::max(1,font_size/8), line=0, widest=0; for(const char *p=text;*p;++p){if(*p=='\n'){widest=std::max(widest,line);line=0;}else line+=6*scale;} return std::max(widest,line); }
	void draw_text_at(int x, int y, int font_size, const char *text, uint32_t color, void *font = nullptr) { (void)font; if(!text)return; int scale=std::max(1,font_size/8), origin_x=x; for(const char *p=text;*p;++p){if(*p=='\n'){x=origin_x;y+=9*scale;continue;} const uint8_t *rows=glyph(*p); for(int row=0;row<7;++row) for(int col=0;col<5;++col) if(rows[row]&(1u<<(4-col))) for(int yy=0;yy<scale;++yy)for(int xx=0;xx<scale;++xx){int px=x+col*scale+xx,py=y+row*scale+yy;if(px>=0&&py>=0&&px<w&&py<h)device_pixels[static_cast<size_t>(py)*w+px]=color;} x+=6*scale;} upload_pixels(); }
	void draw_text(int x, int y, int width, int height, const char *text, uint32_t color, void *font = nullptr) { (void)height; draw_text_at(x,y,std::min(16,std::max(8,width/8)),text,color,font); }
	void present() { check(clEnqueueReadBuffer(queue, pixels, CL_TRUE, 0, host_pixels.size() * sizeof(uint32_t), host_pixels.data(), 0, nullptr, nullptr), "Could not read OpenCL framebuffer"); SDL_UpdateTexture(texture, nullptr, host_pixels.data(), w * static_cast<int>(sizeof(uint32_t))); SDL_RenderClear(renderer); SDL_RenderCopy(renderer, texture, nullptr, nullptr); SDL_RenderPresent(renderer); }
	const uint32_t *framebuffer() const { return host_pixels.data(); }
};

#endif
