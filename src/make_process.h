#pragma once

#include "process.h"
#include <string>

process make_swaybg_process(const std::string& executable_path, const std::string& wallpaper, const std::string& output);
process make_swaylock_process(const std::string& executable_path, const std::string& wallpaper);
process make_awww_process(const std::string& executable_path, const std::string& wallpaper, const std::string& output);
std::string blur_image(const std::string& executable_path, const std::string& wallpaper);
