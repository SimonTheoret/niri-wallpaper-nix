#pragma once
#include "apply_wallpaper.h"
#include "make_process.h"
#include "IWallpaperInstance.h"
#include <string>

class AwwwInstance : public IWallpaperInstance {
	public:

	AwwwInstance(const std::string& swaybg_path, const std::string& outputs)
	: _awww_path(swaybg_path), _outputs(outputs) 
	{

	}

	void set_wallpaper(const std::string& wallpaper_path) override {
		process awww_process = make_awww_process(_awww_path, wallpaper_path, _outputs);
		awww_process.exec();
		awww_process.wait();
	};

	private:

	std::string _awww_path;
	std::string _outputs;
};
