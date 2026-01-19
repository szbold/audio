#pragma once

#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"

enum AppState { APP_RUNNING, APP_STOPPED };

typedef struct App {
	SDL_Window* window;
	SDL_Renderer* renderer;
	int width;
	int height;
	enum AppState close;
} App;

void App_init(App* app, const char* window_title, int w, int h);
void App_deinit(App* app);
void start(App* app);
SDL_FPoint global_coords_to_window_coords(SDL_FPoint origin, int w, int h, SDL_FPoint p);
void draw_point(App* app, SDL_FPoint p, SDL_Color c);
void draw_points(App* app, SDL_FPoint* points, size_t N_points, SDL_Color c);
void draw_line(App* app, SDL_FPoint p1, SDL_FPoint p2, SDL_Color c);
void run(App* app);

