#include "make_process.h"
#include <string>

process make_swaybg_process(const std::string& executable_path, const std::string& wallpaper, const std::string& output) {
		return process(executable_path, {"-o", output, "-i", wallpaper, "-m", "fill"});
}

process make_swaylock_process(const std::string& executable_path, const std::string& wallpaper) {
		return process(executable_path, {"-i", wallpaper});
}

process make_awww_process(const std::string& executable_path, const std::string& wallpaper, const std::string& output) {
		return process(executable_path, {"img", "--transition-type=none", wallpaper});
}

std::string blur_image(const std::string& executable_path, const std::string& wallpaper) {
	const std::string bluredWallpaperPath = "/tmp/awww_blured";
	process magickBlur(executable_path, {wallpaper, "-blur", "0x16", bluredWallpaperPath});
	magickBlur.exec();
	magickBlur.wait();
	return bluredWallpaperPath;
}
