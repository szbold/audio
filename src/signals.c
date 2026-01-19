#include <math.h>
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>
#include <SDL3/SDL_video.h>
#include "signals.h"
#include "endianness.h"

static void parse_headers(WavData* wav_data, FILE* file) {
	size_t SINGLE_BYTE = sizeof(char);
	// verify RIFF header
	char riff_id[RIFF_CHUNK_ID_LENGTH];
	fread(riff_id, sizeof(char), RIFF_CHUNK_ID_LENGTH, file);

	assert(strncmp(riff_id, "RIFF", RIFF_CHUNK_ID_LENGTH) == 0);

	// read length of file
	fread(&wav_data->file_size, sizeof(uint32_t), 1, file);

	// subtract 4 as in the specification
	wav_data->file_size -= 4;

	// verify "WAVE" and "fmt "
	char wave_id[WAVE_CHUNK_ID_LENGTH];
	fread(wave_id, sizeof(char), WAVE_CHUNK_ID_LENGTH, file);

	assert(strncmp(wave_id, "WAVE", RIFF_CHUNK_ID_LENGTH) == 0);

	char fmt_id[FMT_CHUNK_ID_LENGTH];
	fread(fmt_id, sizeof(char), FMT_CHUNK_ID_LENGTH, file);

	assert(strncmp(fmt_id, "fmt ", FMT_CHUNK_ID_LENGTH) == 0); // space required

	// fmt header length
	fread(&wav_data->fmt_chunk_size, sizeof(uint32_t), 1, file);

	// format code
	fread(&wav_data->format, sizeof(uint16_t), 1, file);

	// n-channels
	fread(&wav_data->channels, sizeof(uint16_t), 1, file);

	// sampling rate
	fread(&wav_data->samples_per_second, sizeof(uint32_t), 1, file);

	// data rate
	fread(&wav_data->avg_bytes_per_second, sizeof(uint32_t), 1, file);

	// data block size
	fread(&wav_data->block_align, sizeof(uint16_t), 1, file);

	// bits per sample
	fread(&wav_data->bits_per_sample, sizeof(uint16_t), 1, file);

	printf("Format code: %#x\n", wav_data->format);
	printf("Channels: %d\n", wav_data->channels);
	printf("Sampling rate: %d\n", wav_data->samples_per_second);
	printf("Data rate: %d\n", wav_data->avg_bytes_per_second);
	printf("Block align: %d\n", wav_data->block_align);
	printf("Bits per samples: %d\n", wav_data->bits_per_sample);
}

void parse_data(WavData* wav_data, FILE* file) {
	char data_id[DATA_CHUNK_ID_LENGTH];
	fread(data_id, sizeof(char), DATA_CHUNK_ID_LENGTH, file);
	assert(strncmp(data_id, "data", FMT_CHUNK_ID_LENGTH) == 0); // space required

	fread(&wav_data->data_chunk_size, sizeof(uint32_t), 1, file);

	wav_data->bytes_per_sample = wav_data->bits_per_sample / 8;
	size_t data_length = wav_data->data_chunk_size / wav_data->bytes_per_sample;
	wav_data->data = malloc(data_length * sizeof(float));

	for (size_t i = 0; i < data_length; i++) {
		// will only work for 16 bits per sample
		int16_t sample_raw = 0;

		fread(&sample_raw, sizeof(int16_t), 1, file);

		float sample = sample_raw / 32768.0;
		wav_data->data[i] = sample;
	}
}

void wav_data_parse(WavData* wav_data, FILE* file) {
	parse_headers(wav_data, file);
	parse_data(wav_data, file);
}

void wav_data_deinit(WavData *wav_data) {
	if (wav_data != NULL) {
		free(wav_data->data);
		free(wav_data);
	}
}

size_t signal_generate_samples(Signal* signal, float** samples_ptr, size_t samples_per_second, float duration) {
	size_t num_samples = samples_per_second * (size_t)duration;
	*samples_ptr = malloc(num_samples * sizeof(float));

	if (*samples_ptr == NULL) {
		fprintf(stderr, "Failed allocating memory for: samples @ %s\n", __func__);
		return 0;
	}

	float* samples = *samples_ptr;

	for (size_t i = 0; i < num_samples; i++) {
		float time = i / (float)samples_per_second;
		float angle = time * 2 * M_PI;
		samples[i] = signal->amplitude * sin(angle * signal->frequency + signal->phase);
	}

	return num_samples;
}

