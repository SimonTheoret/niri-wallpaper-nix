#pragma once
#include "apply_wallpaper.h"
#include "make_process.h"
#include "IWallpaperInstance.h"
#include <string>


class AwwwInstance : public IWallpaperInstance {

	using string = std::string;

	public:

	AwwwInstance(const string& swaybg_path, const string& outputs, const string& namespace_name = "")
	: _awww_path(swaybg_path), _outputs(outputs), _namespace_name(namespace_name)
	{

	}

	void set_wallpaper(const string& wallpaper_path) override {
		std::vector<const char*> args {
			"img",
			"--transition-type=none",
			wallpaper_path.c_str()
		};
		if (!_namespace_name.empty()) {
			args.push_back("--namespace");
			args.push_back(_namespace_name.c_str());
		}
		process awww_process = process(_awww_path, args);
		awww_process.exec();
		awww_process.wait();
	};

	private:

	string _awww_path;
	string _outputs;
	string _namespace_name;
};
