#pragma once

#ifdef STANDALONE_TEST

#define CL_TARGET_OPENCL_VERSION 300
#include <CL/cl.h>
#include <SDL.h>
#include <cstdint>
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
		pixels = clCreateBuffer(context, CL_MEM_READ_WRITE | CL_MEM_COPY_HOST_PTR, host_pixels.size() * sizeof(uint32_t), host_pixels.data(), &status);
		check(status, "Could not create OpenCL framebuffer");
	}
	~Display() { if (pixels) clReleaseMemObject(pixels); if (fill_kernel) clReleaseKernel(fill_kernel); if (program) clReleaseProgram(program); if (queue) clReleaseCommandQueue(queue); if (context) clReleaseContext(context); if (texture) SDL_DestroyTexture(texture); if (renderer) SDL_DestroyRenderer(renderer); if (window) SDL_DestroyWindow(window); SDL_Quit(); }
	bool process_events() { SDL_Event event; while (SDL_PollEvent(&event)) if (event.type == SDL_QUIT || (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE)) return false; return true; }
	void draw_rect(int x, int y, int width, int height, uint32_t color) { fill(x, y, width, height, color, false, 0); }
	void draw_rounded_rect(int x, int y, int width, int height, int radius, uint32_t color) { fill(x, y, width, height, color, true, radius < 0 ? 0 : radius); }
	void present() { check(clEnqueueReadBuffer(queue, pixels, CL_TRUE, 0, host_pixels.size() * sizeof(uint32_t), host_pixels.data(), 0, nullptr, nullptr), "Could not read OpenCL framebuffer"); SDL_UpdateTexture(texture, nullptr, host_pixels.data(), w * static_cast<int>(sizeof(uint32_t))); SDL_RenderClear(renderer); SDL_RenderCopy(renderer, texture, nullptr, nullptr); SDL_RenderPresent(renderer); }
	const uint32_t *framebuffer() const { return host_pixels.data(); }
};

#endif
