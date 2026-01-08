#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <unistd.h>
#include <vector>
#include <stdint.h>
#include <assert.h>
#include <stdfloat>
#include <SDL3/SDL_video.h>
#include <stdfloat>
#include "signals.h"
#include "endianness.h"

Wav::Wav() {}

void Wav::read_headers(std::ifstream& file_stream) {
	// verify RIFF header
	std::string riff_id(RIFF_CHUNK_ID_LENGTH, 0);
	file_stream.read(riff_id.data(), RIFF_CHUNK_ID_LENGTH);

	assert(riff_id == "RIFF");

	// read length of file
	file_stream.read((char*)&m_file_size, SIZE_CHUNK_LENGTH);

	// subtract 4 as in the specification
	m_file_size -= FOUR_BYTES;

	// ignore WAVE and fmt\0
	std::string wave_id(WAVE_CHUNK_ID_LENGTH, 0);
	file_stream.read(wave_id.data(), WAVE_CHUNK_ID_LENGTH);
	assert(wave_id == "WAVE");

	std::string fmt_id(FMT_CHUNK_ID_LENGTH, 0);
	file_stream.read(fmt_id.data(), FMT_CHUNK_ID_LENGTH);
	assert(fmt_id == "fmt ");

	// fmt header length
	file_stream.read((char*)&m_fmt_chunk_size, FMT_CHUNK_SIZE_LENGTH);

	if (m_fmt_chunk_size != 16) {
		std::cout << "fmt chunk size 16 supported\n";
		exit(1);
	}

	// format code
	file_stream.read((char*)&m_format, FORMAT_CODE_LENGTH);

	if (m_format != WAVE_FORMAT_PCM) {
		std::cout << "Only WAVE_FORMAT_PCM is supported\n";
		exit(1);
	}
	
	// n-channels
	file_stream.read((char*)&m_channels, CHANNELS_LENGTH);

	// sampling rate
	file_stream.read((char*)&m_samples_per_second, SAMPLING_RATE_LENGTH);

	// data rate
	file_stream.read((char*)&m_avg_bytes_per_second, DATA_RATE_LENGTH);

	// data block size
	file_stream.read((char*)&m_block_align, DATA_BLOCK_SIZE_LENGTH);

	// bits per sample
	file_stream.read((char*)&m_bits_per_sample, BITS_PER_SAMPLE_LENGTH);

	std::string data_id(DATA_CHUNK_ID_LENGTH, 0);
	file_stream.read(data_id.data(), DATA_CHUNK_ID_LENGTH);

	assert(data_id == "data");

	file_stream.read((char*)&m_data_chunk_size, DATA_CHUNK_SIZE_LENGTH);

	m_data_chunk_index = file_stream.tellg();

	std::cout << "WAV file length: " << m_file_size << "\n";
	std::cout << "fmt chunk length: " << m_fmt_chunk_size << "\n";
	std::cout << "Format: " << m_format << "\n";
	std::cout << "Channels: " << m_channels << "\n";
	std::cout << "Samples per second: " << m_samples_per_second << "\n";
	std::cout << "Data rate: " << m_avg_bytes_per_second << "\n";
	std::cout << "Data block size (bytes): " << m_block_align << "\n";
	std::cout << "Bits per sample: " << m_bits_per_sample << "\n";
	std::cout << "Data chunk size: " << m_data_chunk_size << "\n";
}

void Wav::read_data(std::ifstream& file_stream) {
	uint8_t bytes_per_sample = m_bits_per_sample / 8;
	m_data.resize(m_data_chunk_size / bytes_per_sample);

	for (size_t i = 0; i < m_data.size(); i++) {
		// will only work for 16 bits per sample
		int16_t sample_raw = 0;

		file_stream.read((char*)&sample_raw, TWO_BYTES);

		float sample = sample_raw / 32768.0;
		m_data[i] = sample;
	}
}

const std::vector<float>& Wav::get_signal() {
	return m_data;
}


void Wav::read(std::ifstream& file_stream) {
	read_headers(file_stream);
	read_data(file_stream);
}

