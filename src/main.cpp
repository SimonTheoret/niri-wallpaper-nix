#include "rei-args/args.h"
#include "process.h"
#include "wallpapers.h"
#include "make_process.h"
#include <cstdio>
#include <exception>
#include <filesystem>
#include <iostream>
#include <ostream>
#include <print>
#include <string>

int main(int argc, char** argv, char** envp) {

	try {
		auto args_definition = rei::args::args_definition {
			{
				{"path", {
					.description = "The path to the directory containing the wallpapers",
					.type = rei::args::string,
					.order = 0,
					.direct = true
				}},
				{"output", {
					.aliases = {"o"},
					.description = "The outputs as shown with the command `swaymsg -t get_outputs`, by default the wallpaper will be applied to all outputs",
					.type = rei::args::string,
				}},
				{"interval", {
					.aliases = {"i"},
					.description = "Specify the interval between wallpapers in seconds",
					.type = rei::args::integer,
				}},
				{"never-random", {
					.description = "if set, wallpapers order is based on the names of the files",
					.type = rei::args::boolean,
				}},
				{"lock", {
					.description = "Lock the screen using swaylock instead of applying a wallpaper",
					.type = rei::args::boolean,
				}},
				{"help", {
					.aliases = {"h"},
					.description = "Show help",
					.type = rei::args::boolean,
				}},
				{"path-swaybg", {
					.description = "Set the path for executing swaybg",
					.type = rei::args::string,
				}},
				{"path-swaylock", {
					.description = "Set the path for executing swaylock",
					.type = rei::args::string,
				}},
				{"path-awww", {
					.description = "Set the path for executing awww",
					.type = rei::args::string,
				}},
				{"path-magick", {
					.description = "Set the path for executing magick",
					.type = rei::args::string,
				}},
			}
		};
		auto args_parsing_result = rei::args::parse_args(argc, argv, args_definition);

		if (args_parsing_result.error.has_value()) {
			std::cout << args_parsing_result.error.value() << std::endl;
			args_definition.print_help();
			return 1;
		}

		auto& args_values = args_parsing_result.values.value();

		if (args_values.exists("help")) {
			args_definition.print_help();
			return 0;
		}

		std::string exe_path_swaybg = "/usr/bin/swaybg";
		if (args_values.exists("path-swaybg")) {
			exe_path_swaybg = args_values.get_string("path-swaybg");
		}

		if (!std::filesystem::exists(exe_path_swaybg)) {
			std::println(stderr, "Executable for swaybg not found: {}", exe_path_swaybg);
			return 1;
		}

		std::string exe_path_swaylock = "/usr/bin/swaylock";
		if (args_values.exists("path-swaylock")) {
			exe_path_swaylock = args_values.get_string("path-swaylock");
		}

		if (!std::filesystem::exists(exe_path_swaylock)) {
			std::println(stderr, "Executable for swaylock not found: {}", exe_path_swaylock);
			return 1;
		}

		std::string exe_path_awww = "/usr/bin/awww";
		std::string old_exe_path_swww = "/usr/bin/swww";
		if (args_values.exists("path-awww")) {
			exe_path_awww = args_values.get_string("path-awww");
		} else if (!std::filesystem::exists(exe_path_awww)) {
			/* This is to support the previous name of `awww` which was `swww` */
			exe_path_awww = old_exe_path_swww;
		}

		if (!std::filesystem::exists(exe_path_awww)) {
			std::println(stderr, "Executable for awww not found: {}", exe_path_awww);
			std::println(stderr, "By default this program looks for {} or {}", exe_path_awww, old_exe_path_swww);
			return 1;
		}

		std::string exe_path_magick = "/usr/bin/magick";
		if (args_values.exists("path-magick")) {
			exe_path_magick = args_values.get_string("path-magick");
		}

		if (!std::filesystem::exists(exe_path_magick)) {
			std::println(stderr, "Executable for magick not found: {}", exe_path_magick);
			return 1;
		}

		const std::string path = args_values.get_string("path");
		const std::string output = args_values.exists("output") ? args_values.get_string("output") : "*";

		wallpapers wallpapers(path);

		if (!args_values.exists("never-random")) {
			wallpapers.shuffle();
		}

		if (args_values.exists("lock")) {
			process swaylock_process = make_swaylock_process(exe_path_swaylock, wallpapers.next());
			swaylock_process.exec();
			swaylock_process.wait();
			return 0;
		}

		const auto current_wallpaper = wallpapers.next();

		const auto blured_image_path = blur_image(exe_path_magick, current_wallpaper);
		process awww_process = make_awww_process(exe_path_awww, blured_image_path, output);
		awww_process.exec();
		awww_process.wait();

		process swaybg_process = make_swaybg_process(exe_path_swaybg, current_wallpaper, output);
		swaybg_process.exec();

		if (args_values.exists("interval")) {
			int interval = args_values.get_int("interval");
			while (true) {
				sleep(interval);
				const auto current_wallpaper = wallpapers.next();

				const auto blured_image_path = blur_image(exe_path_magick, current_wallpaper);
				process awww_process = make_awww_process(exe_path_awww, blured_image_path, output);
				awww_process.exec();
				awww_process.wait();

				process new_swaybg_process = make_swaybg_process(exe_path_swaybg, current_wallpaper, output);
				new_swaybg_process.exec();

				sleep(1);
				swaybg_process.kill();
				swaybg_process = new_swaybg_process;
			}
		} else {
			char ch;
			while (ch != 'q') {
				ch = std::cin.get();
			}
		}

		swaybg_process.kill();
		return 0;
	} catch (std::exception& e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}
}
