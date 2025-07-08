#include "make_process.h"
#include <string>

process make_swaybg_process(const std::string& executable_path, const std::string& wallpaper, const std::string& output) {
		return process(executable_path, {"-o", output.c_str(), "-i", wallpaper.c_str(), "-m", "fill"});
}

process make_swaylock_process(const std::string& executable_path, const std::string& wallpaper) {
		return process(executable_path, {"-i", wallpaper.c_str()});
}

process make_swww_process(const std::string& executable_path, const std::string& wallpaper, const std::string& output) {
		return process(executable_path, {"img", "--transition-type=none", wallpaper.c_str()});
}

std::string blur_image(const std::string& executable_path, const std::string& wallpaper) {
	const std::string bluredWallpaperPath = "/tmp/swww_blured";
	process magickBlur(executable_path, {wallpaper.c_str(), "-blur", "0x16", bluredWallpaperPath.c_str()});
	magickBlur.exec();
	magickBlur.wait();
	return bluredWallpaperPath;
}
