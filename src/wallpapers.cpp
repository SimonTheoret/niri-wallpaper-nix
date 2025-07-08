#include "wallpapers.h"
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <ostream>
#include <stdexcept>

wallpapers::wallpapers(const std::string& directoryPath) : directory_path(directoryPath) {

	for (const auto& entry : std::filesystem::directory_iterator(directoryPath)) {
		if (!is_valid_path(entry.path())) {
			continue;
		}
		wallpapers_path.push_back(entry.path());
	}
	if (wallpapers_path.size() == 0) {
		throw std::runtime_error("Directory '" + directoryPath + "' doesn't contain any valid wallapers\n\
Allowed extension are .png, .jpg, .jpeg");
	}
	e1 = std::default_random_engine(r());
	uniform_dist = std::uniform_int_distribution<int>(0, wallpapers_path.size());
	wallpapers_path_queue = wallpapers_path;
}

void wallpapers::shuffle() {
	wallpapers_path_queue = wallpapers_path;
	std::ranges::shuffle(wallpapers_path_queue, e1);
}

const std::string& wallpapers::next() {
	if (wallpapers_path_queue.size() == 0) {
		throw std::runtime_error("No valid wallpapers found when calling Wallpapers::next method");
	}
	const std::string& wallpaperPath = wallpapers_path_queue[current_wallpaper_index];
	current_wallpaper_index = (current_wallpaper_index + 1) % wallpapers_path_queue.size();
	return wallpaperPath;
}

bool wallpapers::is_valid_path(const std::string& path) const {
	static std::array validExtensions {"jpg", "jpeg", "png"};

	for (const auto& extension : validExtensions) {
		if (path.ends_with(extension)) {
			return true;
		}
	}
	return false;
}
