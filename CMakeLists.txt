cmake_minimum_required(VERSION 3.28)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(audio_analyzer)

add_executable(audio_analyzer)

target_sources(audio_analyzer
	PRIVATE
		src/main.cpp
		src/app.cpp
		src/signals.cpp
		src/app.h
		src/signals.h
)

set_property(TARGET audio_analyzer PROPERTY CXX_STANDARD 23)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# Link to the actual SDL3 library.
target_link_libraries(audio_analyzer PRIVATE SDL3::SDL3)
