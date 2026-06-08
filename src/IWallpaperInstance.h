#pragma once
#include <string>

class IWallpaperInstance {
	public:

	virtual void set_wallpaper(const std::string& wallpaper_path) = 0;

	virtual ~IWallpaperInstance() {};

};
