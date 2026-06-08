#pragma once
#include "make_process.h"
#include "process.h"
#include "IWallpaperInstance.h"
#include <optional>
#include <string>

class SwaybgInstance : public IWallpaperInstance {
	public:

	SwaybgInstance(const std::string& swaybg_path, const std::string& outputs)
	: _swaybg_path(swaybg_path), _outputs(outputs) 
	{

	}

	void set_wallpaper(const std::string& wallpaper_path) override {
		process new_swaybg_process = make_swaybg_process(_swaybg_path, wallpaper_path, _outputs);
		new_swaybg_process.exec();
		if (_swaybg_process.has_value()) {
			sleep(1);
			_swaybg_process->kill();
		}
		_swaybg_process = std::move(new_swaybg_process);
	};


	~SwaybgInstance() override {

	};

	private:

	std::string _swaybg_path;
	std::string _outputs;
	std::optional<process> _swaybg_process;
};
