#pragma once

#include <unistd.h>
#include <stdint.h>
#include <stdio.h>

#define RIFF_CHUNK_ID_LENGTH 4
#define SIZE_CHUNK_LENGTH 4
#define WAVE_CHUNK_ID_LENGTH 4
#define FMT_CHUNK_ID_LENGTH 4
#define FMT_CHUNK_SIZE_LENGTH 4
#define DATA_CHUNK_ID_LENGTH 4
#define DATA_CHUNK_SIZE_LENGTH 4

// these should add up to 16
#define FORMAT_CODE_LENGTH 2
#define CHANNELS_LENGTH 2
#define SAMPLING_RATE_LENGTH 4
#define DATA_RATE_LENGTH 4
#define DATA_BLOCK_SIZE_LENGTH 2
#define BITS_PER_SAMPLE_LENGTH 2

// formats as in the spec
#define WAVE_FORMAT_PCM 0x0001
#define WAVE_FORMAT_IEEE_FLOAT 0x0003
#define WAVE_FORMAT_ALAW 0x0006
#define WAVE_FORMAT_MULAW 0x0007
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

typedef struct {
	uint32_t file_size;
	uint32_t fmt_chunk_size;
	uint16_t channels;
	uint16_t format;
	uint32_t samples_per_second;
	uint32_t avg_bytes_per_second;
	uint16_t block_align;
	uint16_t bits_per_sample;
	uint8_t bytes_per_sample;
	uint32_t data_chunk_size;

	size_t data_chunk_index;

	float* data;
} WavData;

void wav_data_parse(WavData* wav_data, FILE* file_stream);
void wav_data_deinit(WavData* wav_data);

typedef struct {
	float frequency;
	float amplitude;
	float phase;
} Signal;

size_t signal_generate_samples(Signal* signal, float** samples_ptr, size_t samples_per_second, float duration);
