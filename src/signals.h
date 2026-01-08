#pragma once

#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <unistd.h>
#include <vector>
#include <stdint.h>
#include <assert.h>
#include <stdfloat>

constexpr const uint8_t EIGHT_BITS = 8;
constexpr const uint8_t FOUR_BYTES = 4;
constexpr const uint8_t TWO_BYTES = 2;

constexpr const uint8_t RIFF_CHUNK_ID_LENGTH = FOUR_BYTES;
constexpr const uint8_t SIZE_CHUNK_LENGTH = FOUR_BYTES;
constexpr const uint8_t WAVE_CHUNK_ID_LENGTH = FOUR_BYTES;
constexpr const uint8_t FMT_CHUNK_ID_LENGTH = FOUR_BYTES;
constexpr const uint8_t FMT_CHUNK_SIZE_LENGTH = FOUR_BYTES;
constexpr const uint8_t DATA_CHUNK_ID_LENGTH = FOUR_BYTES;
constexpr const uint8_t DATA_CHUNK_SIZE_LENGTH = FOUR_BYTES;

// these should add up to 16
constexpr const uint8_t FORMAT_CODE_LENGTH = TWO_BYTES;
constexpr const uint8_t CHANNELS_LENGTH = TWO_BYTES;
constexpr const uint8_t SAMPLING_RATE_LENGTH = FOUR_BYTES;
constexpr const uint8_t DATA_RATE_LENGTH = FOUR_BYTES;
constexpr const uint8_t DATA_BLOCK_SIZE_LENGTH = TWO_BYTES;
constexpr const uint8_t BITS_PER_SAMPLE_LENGTH = TWO_BYTES;

// formats as in the spec
constexpr const uint16_t WAVE_FORMAT_PCM = 0x0001;
constexpr const uint16_t WAVE_FORMAT_IEEE_FLOAT = 0x0003;
constexpr const uint16_t WAVE_FORMAT_ALAW = 0x0006;
constexpr const uint16_t WAVE_FORMAT_MULAW = 0x0007;
constexpr const uint16_t WAVE_FORMAT_EXTENSIBLE = 0xFFFE;

using byte = char;

class Wav {
	uint32_t m_file_size = 0;
	uint32_t m_fmt_chunk_size = 0;
	uint16_t m_channels = 0;
	uint16_t m_format = 0;
	uint32_t m_samples_per_second = 0;
	uint32_t m_avg_bytes_per_second = 0;
	uint16_t m_block_align = 0;
	uint16_t m_bits_per_sample = 0;
	uint32_t m_data_chunk_size = 0;

	size_t m_data_chunk_index = 0;

	std::vector<float> m_data;

	void read_headers(std::ifstream& file_stream);
	void read_data(std::ifstream& file_stream);
public:
	Wav();
	void read(std::ifstream& file_stream);
	void print_head();
	const std::vector<float>& get_signal();
};
