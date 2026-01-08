#pragma once
#include <vector>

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
	SDL_FPoint global_coords_to_window_coords(SDL_FPoint p);
	void draw_point(SDL_FPoint p, SDL_Color c);
	void draw_points(std::vector<SDL_FPoint>& points, SDL_Color c);
	void draw_line(SDL_FPoint p1, SDL_FPoint p2, SDL_Color c);
	void run();
};

