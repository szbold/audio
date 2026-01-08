#include "app.h"
#include "signals.h"
#include <fstream>
#include <ranges>
#include "colors.h"

#define WIDTH 1280
#define HEIGHT 720

int main() {
	App app{"Audio Test", WIDTH, HEIGHT};
	std::ifstream file{"resources/voice.wav"};
	Wav wav{};

	wav.read(file);

	auto signal = wav.get_signal();

	auto points_view = signal |
		std::views::enumerate |
		std::views::transform([&](const auto& iter_pair){
			auto [ index, value ] = iter_pair;
			float x = ((((float)index / signal.size()) * 2) - 1) * WIDTH;
			float y = value * HEIGHT;
			return app.global_coords_to_window_coords(SDL_FPoint{ x, y });
		});

	std::vector<SDL_FPoint> point_coords{points_view.begin(), points_view.end()};

	app.start();
	app.draw_line(SDL_FPoint{-(float)WIDTH/2.0, 0}, SDL_FPoint{(float)WIDTH/2.0, 0}, WHITE);
	app.draw_points(point_coords, RED);
	app.run();
}
