cmake_minimum_required(VERSION 3.29.3)

project(
  niri-wallpaper
  VERSION 1.0
  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)

add_executable(niri-wallpaper
	src/main.cpp
	src/wallpapers.cpp
	src/process.cpp
	src/make_process.cpp
	src/apply_wallpaper.cpp
)

add_subdirectory(external/rei-args)
target_link_libraries(niri-wallpaper PRIVATE rei-args)
