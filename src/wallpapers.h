#pragma once
#include <random>
#include <string>
#include <vector>

class wallpapers {
	public:

	wallpapers(const std::string& directory_path);

	void shuffle();

	const std::string& next();

	private:

	bool is_valid_path(const std::string& path) const;

	std::vector<std::string> wallpapers_path;
	std::vector<std::string> wallpapers_path_queue;

	std::random_device r;
	std::default_random_engine e1;
	int next_wallpaper_index = 0;
};
