#pragma once

#include "process.h"
#include <algorithm>
#include <string>
#include <utility>

struct WallpaperTools {
	std::string magick_path;
	std::string awww_path;
	std::string swaybg_path;
};

struct ApplyWallpaperConfig {
	bool apply_on_workspaces = true;
	bool apply_on_backdrop = true;
	bool use_swaybg = false;
	std::string output = "*";
	WallpaperTools tools;

};

struct ApplyWallpaperResult {
	process swaybg_process;

	/*ApplyWallpaperResult(ApplyWallpaperResult& o): swaybg_process(std::move(o.swaybg_process)) {*/

	/*};*/
	/*ApplyWallpaperResult(ApplyWallpaperResult&& o): swaybg_process(std::move(o.swaybg_process)) {};*/
	/*ApplyWallpaperResult& operator=(ApplyWallpaperResult&) = delete;*/
	/*ApplyWallpaperResult& operator=(ApplyWallpaperResult&&) {*/
		/*return *this;*/
	/*}*/

	/*~ApplyWallpaperResult() {*/

	/*}*/
};

ApplyWallpaperResult apply_wallpaper(
	const std::string& wallpaper_path, 
	const ApplyWallpaperConfig& config
);
