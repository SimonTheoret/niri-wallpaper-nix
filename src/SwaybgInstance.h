#pragma once
#include "process.h"
#include "IWallpaperInstance.h"
#include <optional>
#include <string>
#include <vector>

class SwaybgInstance : public IWallpaperInstance {
	public:

	SwaybgInstance(const std::string& swaybg_path, const std::vector<std::string>& additional_args)
	: _swaybg_path(swaybg_path), _additional_args(additional_args) 
	{

	}

	void set_wallpaper(const std::string& wallpaper_path) override {

		std::vector<std::string> args {
			"-i",
			wallpaper_path
		};

		if (!_additional_args.empty()) {
			for(auto additional_arg : _additional_args) {
				args.push_back(additional_arg);
			}
		}


		process new_swaybg_process = process(_swaybg_path, args);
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
	std::vector<std::string> _additional_args;
	std::optional<process> _swaybg_process;
};
