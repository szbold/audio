#pragma once

#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"

class App {
	SDL_Window* m_window;
	SDL_Renderer* m_renderer;
	int m_width;
	int m_height;

	bool m_close = false;
public:
	App(const char* window_title, int w, int h);
	~App();
	void start();
	void draw_point(float x, float y);
	void run();
};

