#include <stdio.h>
#include <stdlib.h>
#include "SDL3/SDL_pixels.h"
#include "app.h"
#include "signals.h"
#include "colors.h"

#include <complex.h>
#include <math.h>

#define WIDTH 1280
#define HEIGHT 720

void bit_reverse(double complex* buf, int n) {
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) {
            double complex temp = buf[i];
            buf[i] = buf[j];
            buf[j] = temp;
        }
    }
}

void fft_iterative(double complex* buf, int n) {
    bit_reverse(buf, n);

    for (int len = 2; len <= n; len <<= 1) {
        double angle = -2.0 * M_PI / len;
        double complex wlen = cexp(I * angle);
        for (int i = 0; i < n; i += len) {
            double complex w = 1.0;
            for (int j = 0; j < len / 2; j++) {
                double complex u = buf[i + j];
                double complex v = buf[i + j + len / 2] * w;
                buf[i + j] = u + v;
                buf[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
}

void fft(double complex* buf, double complex* out, int n, int step) {
	if (step < n) {
		fft(out, buf, n, step * 2);
		fft(out + step, buf + step, n, step * 2);

		for (int i = 0; i < n; i += 2 * step) {
			double complex t = cexp(-I * M_PI * i / n) * out[i + step];
			buf[i / 2] = out[i] + t;
			buf[(i + n) / 2] = out[i] - t;
		}
	}
}

void apply_hann_window(float* samples, int n_samples) {
    for (int i = 0; i < n_samples; i++) {
        // Calculate the window value for this index
        double multiplier = 0.5 * (1.0 - cos(2.0 * M_PI * i / (n_samples - 1)));
        
        // Multiply the sample by the window
        samples[i] *= multiplier;
    }
}

int main() {
	/*
	const char* path = "resources/voice.wav";
	FILE* fp = fopen(path, "rb");

	if (fp == NULL) {
		fprintf(stderr, "File %s does not exist.\n", path);
	}

	WavData* wav_data = malloc(sizeof(WavData));

	if (wav_data == NULL) {
		fprintf(stderr, "Failed allocating wav_data\n");
	}

	wav_data_parse(wav_data, fp);
	*/

	Signal signal = { .frequency = 1.0, .amplitude = 0.5, .phase = 0.0 };

	float* samples = NULL;

	size_t n_samples = signal_generate_samples(&signal, &samples, 64, 1.0);

	const size_t N = 64;
	float* samples_padded = malloc(N * sizeof(float));

	memset(samples_padded, 0, N * sizeof(float));

	memcpy(samples_padded, samples, n_samples);

	// size_t n_samples = wav_data->data_chunk_size / wav_data->bytes_per_sample;
	// float* samples = wav_data->data;
	
	apply_hann_window(samples_padded, N);

	double complex* out = malloc(sizeof(double complex) * N);

	for (size_t i = 0; i < N; i++) {
		out[i] = samples[i] + 0 * I;
	}

	fft_iterative(out, N);

	float max_bin_value = 0;

	float* fft_frequencies = malloc(sizeof(float) * N >> 1);

	for (size_t i = 0; i < N >> 1; i++) {
		fft_frequencies[i] = cabs(out[i]) / (N >> 1);
		if (fft_frequencies[i] > max_bin_value) max_bin_value = fft_frequencies[i];
	}

	for (size_t i = 0; i < N >> 1; i++) {
		// fft_frequencies[i] = fft_frequencies[i] / max_bin_value;
		printf("Bin %d: %f\n", i, fft_frequencies[i]);
	}

	free(out);



	SDL_FPoint* points = malloc(n_samples * sizeof(SDL_FPoint));

	for (size_t i = 0; i < n_samples; i++) {
		SDL_FPoint curr = { .x = (((i / (float)n_samples) * 2) - 1) * WIDTH / 2, .y = samples[i] * HEIGHT / 2 };
		points[i] = curr;
	}

	App* app = malloc(sizeof(App));

	App_init(app, "Test title", WIDTH, HEIGHT);

	start(app);

	const SDL_Color RED = {0xff, 0xff, 0xff, SDL_ALPHA_OPAQUE};

	draw_points(app, points, n_samples, RED);

	run(app);

	App_deinit(app);

	free(samples); // only for testing
	free(samples_padded); // only for testing
	free(points);
	free(fft_frequencies);
	// wav_data_deinit(wav_data);

}
