#include <stdio.h>
#include <unistd.h>

#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_events.h"
#include "app.h"

void App_init(App* app, const char* window_title, int w, int h) {
	if (app == NULL) {
		app = malloc(sizeof(App));
	}

	app->width = w;
	app->height = h;
	app->close = 0;
	app->window = NULL;
	app->renderer = NULL;

	SDL_CreateWindowAndRenderer(window_title, w, h, 0, &app->window, &app->renderer);
}

void App_deinit(App* app) {
	if (app == NULL) return;

	SDL_DestroyRenderer(app->renderer);
	SDL_DestroyWindow(app->window);
	SDL_Quit();

	free(app);
}

SDL_FPoint global_coords_to_window_coords(SDL_FPoint origin, int w, int h, SDL_FPoint p) {
	SDL_FPoint point = { .x = p.x + (float)(w / 2.0) + origin.x, .y = - p.y + (float)(h / 2.0) + origin.y };
	return point;
}

void start(App* app) {
	SDL_RenderClear(app->renderer);

	SDL_SetRenderDrawColor(app->renderer, 0x00, 0xff, 0x00, SDL_ALPHA_OPAQUE);
	SDL_RenderPresent(app->renderer);
}

void draw_point(App* app, SDL_FPoint p, SDL_Color c) {
	SDL_FPoint app_origin = { .x = 0, .y = 0 };
	SDL_FPoint localized_point = global_coords_to_window_coords(app_origin, app->width, app->height, p);

	SDL_SetRenderDrawColor(app->renderer, c.r, c.g, c.b, c.a);
	SDL_RenderPoint(app->renderer, localized_point.x, localized_point.y);
	SDL_RenderPresent(app->renderer);
}

void draw_points(App* app, SDL_FPoint* points, size_t N_points, SDL_Color c) {
	SDL_FPoint app_origin = { .x = 0, .y = 0 };
	SDL_FPoint* localized_points = malloc(N_points * sizeof(SDL_FPoint));

	// this is bad
	if (localized_points == NULL) {
		fprintf(stderr, "Failed allocating memory for: localized_points @ %s\n", __func__);
		return;
	}

	for (size_t i = 0; i < N_points; i++) {
		localized_points[i] = global_coords_to_window_coords(app_origin, app->width, app->height, points[i]);
	}

	SDL_SetRenderDrawColor(app->renderer, c.r, c.g, c.b, c.a);
	SDL_RenderPoints(app->renderer, localized_points, N_points);
	SDL_RenderPresent(app->renderer);

	free(localized_points);
}

void draw_line(App* app, SDL_FPoint p1, SDL_FPoint p2, SDL_Color c) {
	SDL_FPoint app_origin = { .x = 0, .y = 0 };

	SDL_FPoint localized_p1 = global_coords_to_window_coords(app_origin, app->width, app->height, p1);
	SDL_FPoint localized_p2 = global_coords_to_window_coords(app_origin, app->width, app->height, p2);

	SDL_SetRenderDrawColor(app->renderer, c.r, c.g, c.b, c.a);
	SDL_RenderLine(app->renderer, localized_p1.x, localized_p1.y, localized_p2.x, localized_p2.y);
	SDL_RenderPresent(app->renderer);
}

void run(App* app) {
	SDL_Event event;

	while (app->close == APP_RUNNING) {
		SDL_PollEvent(&event);

		switch (event.type) {
			case SDL_EVENT_QUIT:
				app->close = APP_STOPPED;
				break;
		}

		SDL_Delay(1);
	}
}

