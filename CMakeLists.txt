cmake_minimum_required(VERSION 3.23)

project(audio_analyzer)

add_executable(audio_analyzer)

target_sources(audio_analyzer
	PRIVATE
		src/main.cxx
)
