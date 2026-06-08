#pragma once
#include "apply_wallpaper.h"
#include "make_process.h"
#include "IWallpaperInstance.h"
#include <print>
#include <string>
#include <ranges>
#include <string_view>
#include <vector>


class AwwwInstance : public IWallpaperInstance {

	using string = std::string;

	public:

	AwwwInstance(const string& swaybg_path, const std::vector<string>& args, bool is_backdrop = false)
	: _awww_path(swaybg_path), _additional_args(args), _is_backdrop(is_backdrop)
	{
		
	}

	void set_wallpaper(const string& wallpaper_path) override {
		std::vector<string> args {
			"img",
			wallpaper_path
		};

		if (!_additional_args.empty()) {
			for(auto additional_arg : _additional_args) {
				args.push_back(additional_arg);
			}
		}

		bool has_namespace = false;

		for (const auto& arg : args) {
			if (arg == "--namespace" || arg == "-n") {
				has_namespace = true;
				break;
			}
		}

		if (_is_backdrop && !has_namespace) {
			args.push_back("--namespace");
			args.push_back("backdrop");
		}

		process awww_process = process(_awww_path, args);
		awww_process.exec();
		awww_process.wait();
	};

	private:

	string _awww_path;
	std::vector<string> _additional_args;
	bool _is_backdrop;
};
