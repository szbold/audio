#include <array>
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>

constexpr const uint8_t EIGHT_BITS = 8;
constexpr const uint8_t FOUR_BYTES = 4;
constexpr const uint8_t TWO_BYTES = 2;

constexpr const uint8_t RIFF_CHUNK_ID_LENGTH = FOUR_BYTES;
constexpr const uint8_t SIZE_CHUNK_LENGTH = FOUR_BYTES;
constexpr const uint8_t WAVE_CHUNK_ID_LENGTH = FOUR_BYTES;
constexpr const uint8_t FMT_CHUNK_ID_LENGTH = FOUR_BYTES;
constexpr const uint8_t FMT_CHUNK_SIZE_LENGTH = FOUR_BYTES;
constexpr const uint8_t DATA_CHUNK_ID_LENGTH = FOUR_BYTES;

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

class Wav {
	uint32_t m_file_size = 0;
	uint32_t m_fmt_chunk_size = 0;
	uint16_t m_channels = 0;
	uint16_t m_format = 0;
	uint32_t m_samples_per_second = 0;
	uint32_t m_avg_bytes_per_second = 0;
	uint16_t m_block_align = 0;
	uint16_t m_bits_per_sample = 0;

	size_t m_data_chunk_index = 0;

	std::vector<std::byte> m_data;

public:
	Wav() {}
	void read_headers(std::ifstream& file_stream) {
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

		m_data_chunk_index = file_stream.tellg();

		std::cout << "WAV file length: " << m_file_size << "\n";
		std::cout << "fmt chunk length: " << m_fmt_chunk_size << "\n";
		std::cout << "Format: " << m_format << "\n";
		std::cout << "Channels: " << m_channels << "\n";
		std::cout << "Samples per second: " << m_samples_per_second << "\n";
		std::cout << "Data rate: " << m_avg_bytes_per_second << "\n";
		std::cout << "Data block size (bytes): " << m_block_align << "\n";
		std::cout << "Bits per sample: " << m_bits_per_sample << "\n";
	}

	void read_data(std::ifstream& file_stream) {
	}
};

int main() {
	std::ifstream wav_file{"resources/voice.wav"};
	Wav wav{};

	wav.read_headers(wav_file);
	std::cout << "Outside ";
	std::cout << wav_file.tellg() << std::endl;
	std::cout << "Success" << std::endl;

	wav_file.close();
	return 0;
}
