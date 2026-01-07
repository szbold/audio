#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include <SDL3/SDL_render.h>
#include <cstdlib>
#include <unistd.h>

#include "app.h"

App::App(const char* window_title, int w, int h): m_width{w}, m_height{h} {
	SDL_CreateWindowAndRenderer(window_title, m_width, m_height, 0, &m_window, &m_renderer);
}

App::~App() {
	SDL_DestroyRenderer(m_renderer);
	SDL_DestroyWindow(m_window);
	SDL_Quit();
}

void App::start() {
	SDL_RenderClear(m_renderer);

	SDL_SetRenderDrawColor(m_renderer, 0x00, 0xff, 0x00, SDL_ALPHA_OPAQUE);

	SDL_FRect rect;
	rect.x = 100;
	rect.y = 100;
	rect.h = 100;
	rect.w = 200;

	SDL_RenderRect(m_renderer, &rect);
	SDL_RenderPresent(m_renderer);
}

void App::draw_point(float x, float y) {
	SDL_SetRenderDrawColor(m_renderer, 0xff, 0xff, 0xff, SDL_ALPHA_OPAQUE);
	SDL_RenderPoint(m_renderer, x, y);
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
			case SDL_EVENT_MOUSE_MOTION:
				float x = rand() % m_width;
				float y = rand() % m_height;
				draw_point(x, y);
		}
	}
}

