#include "wallpapers.h"
#include <algorithm>
#include <filesystem>
#include <stdexcept>

wallpapers::wallpapers(const std::string& directory_path) {

	for (const auto& entry : std::filesystem::directory_iterator(directory_path)) {
		if (!is_valid_path(entry.path())) {
			continue;
		}
		wallpapers_path.push_back(entry.path());
	}
	if (wallpapers_path.size() == 0) {
		throw std::runtime_error("Directory '" + directory_path + "' doesn't contain any valid wallapers\n\
Allowed extension are .png, .jpg, .jpeg");
	}
	e1 = std::default_random_engine(r());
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
	const std::string& wallpaper_path = wallpapers_path_queue[next_wallpaper_index];
	next_wallpaper_index = (next_wallpaper_index + 1) % wallpapers_path_queue.size();
	return wallpaper_path;
}

bool wallpapers::is_valid_path(const std::string& path) const {
	static std::array valid_extensions {"jpg", "jpeg", "png"};

	for (const auto& extension : valid_extensions) {
		if (path.ends_with(extension)) {
			return true;
		}
	}
	return false;
}
