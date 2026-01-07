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
	uint16_t m_channels = 0;
	uint16_t m_format = 0;
	uint32_t m_samples_per_second = 0;
	uint32_t m_avg_bytes_per_second = 0;
	uint16_t m_block_align = 0;
	uint16_t m_bits_per_sample = 0;

	std::vector<std::byte> m_data;

public:
	Wav() {}
	void read_from_file(std::ifstream& file_stream) {
		std::array<char, FOUR_BYTES> buf;

		// ignore RIFF header
		file_stream.read(buf.data(), RIFF_CHUNK_ID_LENGTH);
		std::string riff_id{std::begin(buf), std::end(buf)};

		assert(riff_id == "RIFF");

		// read length of file
		file_stream.read((char*)&m_file_size, SIZE_CHUNK_LENGTH);

		// subtract 4 as in the specification
		m_file_size -= FOUR_BYTES;

		// ignore WAVE and fmt\0
		file_stream.seekg(RIFF_CHUNK_ID_LENGTH + SIZE_CHUNK_LENGTH + WAVE_CHUNK_ID_LENGTH + FMT_CHUNK_ID_LENGTH);


		// read fmt header length
		file_stream.read(buf.data(), FMT_CHUNK_SIZE_LENGTH);

		uint16_t fmt_header_length = 0;
		for (size_t i = 0; i < FMT_CHUNK_SIZE_LENGTH; i++) {
			fmt_header_length |= buf[i] << EIGHT_BITS * i;
		}


		if (fmt_header_length != 16) {
			std::cout << "fmt chunk size 16 supported\n";
			exit(1);
		}

		// read format code
		file_stream.read(buf.data(), FORMAT_CODE_LENGTH);

		for (size_t i = 0; i < FORMAT_CODE_LENGTH; i++) {
			m_format |= buf[i] << EIGHT_BITS * i;
		}

		if (m_format != WAVE_FORMAT_PCM) {
			std::cout << "Only WAVE_FORMAT_PCM is supported\n";
			exit(1);
		}
		
		// read n-channels
		file_stream.read(buf.data(), CHANNELS_LENGTH);

		for (size_t i = 0; i < CHANNELS_LENGTH; i++) {
			m_channels |= buf[i] << EIGHT_BITS * i;
		}

		// read sampling rate
		file_stream.read(buf.data(), SAMPLING_RATE_LENGTH);

		for (size_t i = 0; i < SAMPLING_RATE_LENGTH; i++) {
			printf("%ld %#0x\n", i, buf[i]);
			m_samples_per_second |= buf[i] << EIGHT_BITS * i;
		}

		// read data rate
		file_stream.read(buf.data(), DATA_RATE_LENGTH);

		for (size_t i = 0; i < DATA_RATE_LENGTH; i++) {
			m_avg_bytes_per_second |= buf[i] << EIGHT_BITS * i;
		}

		// read data block size
		file_stream.read(buf.data(), DATA_BLOCK_SIZE_LENGTH);

		for (size_t i = 0; i < DATA_BLOCK_SIZE_LENGTH; i++) {
			m_block_align |= buf[i] << EIGHT_BITS * i;
		}

		// read bits per sample
		file_stream.read(buf.data(), BITS_PER_SAMPLE_LENGTH);

		for (size_t i = 0; i < BITS_PER_SAMPLE_LENGTH; i++) {
			m_bits_per_sample |= buf[i] << EIGHT_BITS * i;
		}

		std::cout << "WAV file length: " << m_file_size << "\n";
		std::cout << "fmt chunk length: " << fmt_header_length << "\n";
		std::cout << "Format: " << m_format << "\n";
		std::cout << "Channels: " << m_channels << "\n";
		std::cout << "Samples per second: " << m_samples_per_second << "\n";
		std::cout << "Data rate: " << m_avg_bytes_per_second << "\n";
		std::cout << "Data block size (bytes): " << m_block_align << "\n";
		std::cout << "Bits per sample: " << m_bits_per_sample << "\n";
	}
};

int main() {
	std::ifstream wav_file{"resources/voice.wav"};
	std::array<char, 10> buf;
	Wav wav{};

	wav.read_from_file(wav_file);

	return 0;
}
