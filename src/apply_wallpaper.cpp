#include "apply_wallpaper.h"
#include "make_process.h"
#include "process.h"
#include <utility>

ApplyWallpaperResult apply_wallpaper(
	const std::string& wallpaper_path,
	const ApplyWallpaperConfig& config
) {

	const auto& tools = config.tools;

	const auto blured_image_path = blur_image(tools.magick_path, wallpaper_path);
	process awww_process = make_awww_process(tools.awww_path, blured_image_path, config.output);
	awww_process.exec();
	awww_process.wait();

	process swaybg_process = make_swaybg_process(tools.swaybg_path, wallpaper_path, config.output);

	ApplyWallpaperResult result = {
		.swaybg_process = std::move(swaybg_process)
	};
	result.swaybg_process.exec();
	return result;
}
