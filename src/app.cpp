#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include <SDL3/SDL_render.h>
#include <cstdlib>
#include <unistd.h>
#include <vector>


#include "app.h"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include "colors.h"

App::App(const char* window_title, int w, int h): m_width{w}, m_height{h} {
	SDL_CreateWindowAndRenderer(window_title, m_width, m_height, 0, &m_window, &m_renderer);
}

App::~App() {
	SDL_DestroyRenderer(m_renderer);
	SDL_DestroyWindow(m_window);
	SDL_Quit();
}

SDL_FPoint App::global_coords_to_window_coords(SDL_FPoint p) {
	return SDL_FPoint{ .x = p.x + (float)(m_width / 2.0), .y = - p.y + (float)(m_height / 2.0) };
}

void App::start() {
	SDL_RenderClear(m_renderer);

	SDL_SetRenderDrawColor(m_renderer, 0x00, 0xff, 0x00, SDL_ALPHA_OPAQUE);
	SDL_RenderPresent(m_renderer);
}

void App::draw_point(SDL_FPoint p, SDL_Color c) {
	auto [ r, g, b, a ] = c;
	auto [x, y] = global_coords_to_window_coords(p);

	SDL_SetRenderDrawColor(m_renderer, r, g, b, SDL_ALPHA_OPAQUE);
	SDL_RenderPoint(m_renderer, x, y);
	SDL_RenderPresent(m_renderer);
}

void App::draw_points(std::vector<SDL_FPoint>& points, SDL_Color c) {
	auto [ r, g, b, a ] = c;

	SDL_SetRenderDrawColor(m_renderer, r, g, b, SDL_ALPHA_OPAQUE);
	SDL_RenderPoints(m_renderer, points.data(), points.size());
	SDL_RenderPresent(m_renderer);
}

void App::draw_line(SDL_FPoint p1, SDL_FPoint p2, SDL_Color c) {
	auto [ r, g, b, a ] = c;
	auto [x1, y1] = global_coords_to_window_coords(p1);
	auto [x2, y2] = global_coords_to_window_coords(p2);

	SDL_SetRenderDrawColor(m_renderer, r, g, b, SDL_ALPHA_OPAQUE);
	SDL_RenderLine(m_renderer, x1, y1, x2, y2);
	SDL_RenderPresent(m_renderer);
}

void App::run() {
	SDL_Event event;

	while (not m_close) {
		SDL_PollEvent(&event);

		switch (event.type) {
			case SDL_EVENT_QUIT:
				m_close = true;
				break;
		}
	}
}

