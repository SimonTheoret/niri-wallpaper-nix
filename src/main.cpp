#include "rei-args/rei-args.h"
#include "AwwwInstance.h"
#include "apply_wallpaper.h"
#include "process.h"
#include "IWallpaperInstance.h"
#include "wallpapers.h"
#include "make_process.h"
#include <exception>
#include <filesystem>
#include <iostream>
#include <memory>
#include <optional>
#include <ostream>
#include <print>
#include <string>
#include <vector>
#include "SwaybgInstance.h"

int main(int argc, char** argv, char** envp) {

	try {
		auto args_definition = rei::args::arguments_definition {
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
				{"no-workspaces-wallpaper", {
					.description = "Do not change change the workspaces wallpaper, in case you only want the backdrop wallpaper",
					.type = rei::args::boolean,
				}},
				{"no-backdrop-wallpaper", {
					.description = "Do not change change the backdrop wallpaper, in case you only want the workspaces wallpaper",
					.type = rei::args::boolean,
				}},
				{"blur-backdrop", {
					.description = "Blur the backdrop wallpaper",
					.type = rei::args::boolean,
				}},
				{"blur-workspaces", {
					.description = "Blur the workspaces wallpaper",
					.type = rei::args::boolean,
				}},
				{"use-swaybg", {
					.description = "Use swaybg instead of awww for the workspaces wallpaper instead of awww",
					.type = rei::args::boolean,
				}},
				{"workspaces-process-args", {
					.description = "Arguments that will be passed to the process of the workspaces wallpaper",
					.type = rei::args::string,
				}},
				{"backdrop-process-args", {
					.description = "Arguments that will be passed to the process of the backdrop wallpaper",
					.type = rei::args::string,
				}},
				{"help", {
					.aliases = {"h"},
					.description = "Show help",
					.type = rei::args::boolean,
				}},
				{"path-awww", {
					.description = "Set the path for executing awww",
					.type = rei::args::string,
				}},
				{"path-swaybg", {
					.description = "Set the path for executing swaybg",
					.type = rei::args::string,
				}},
				{"path-swaylock", {
					.description = "Set the path for executing swaylock",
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
			args_definition.print_help("niri-wallpaper");
			return 1;
		}

		auto& args_values = args_parsing_result.values.value();

		if (args_values.exists("help")) {
			args_definition.print_help("niri-wallpaper");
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

		ApplyWallpaperConfig config = {
			.apply_on_workspaces = !args_values.exists("no-workspaces-wallpaper"),
			.apply_on_backdrop = !args_values.exists("no-backdrop-wallpaper"),
			.use_swaybg = args_values.exists("use-swaybg"),
			.output = output,
			.tools = {
				.magick_path = exe_path_magick,
				.awww_path = exe_path_awww,
				.swaybg_path = exe_path_swaybg
			}
		};

		std::optional<std::unique_ptr<IWallpaperInstance>> workspaces_wallpaper;
		std::optional<std::unique_ptr<IWallpaperInstance>> backdrop_wallpaper;

		std::vector<std::string> workspaces_args;
		std::vector<std::string> backdrop_args;

		bool blur_workspaces = args_values.exists("blur-workspaces");
		bool blur_backdrop = args_values.exists("blur-backdrop");

		using std::operator""sv;

		if (!args_values.get_string("workspaces-process-args").empty()) {
			for(auto arg : std::views::split(args_values.get_string("workspaces-process-args"), " "sv)) {
				workspaces_args.push_back(std::string(std::string_view(arg)));
			}
		}

		if (!args_values.get_string("backdrop-process-args").empty()) {
			for(auto arg : std::views::split(args_values.get_string("backdrop-process-args"), " "sv)) {
				backdrop_args.push_back(std::string(std::string_view(arg)));
			}
		}

		if (!config.apply_on_workspaces && !config.apply_on_backdrop) {
			std::println("You might have made an error using both --no-workspaces-wallpaper and --no-backdrop-wallpaper :)");
			return 1;
		}

		if (!config.apply_on_workspaces && config.use_swaybg) {
			std::println("You might have made an error using both --use-swaybg and --no-workspaces-wallpaper :)");
			return 1;
		}

		if (config.apply_on_workspaces && config.use_swaybg) {
			workspaces_wallpaper = std::make_unique<SwaybgInstance>(exe_path_swaybg, workspaces_args);
		} else if (config.apply_on_workspaces) {
			workspaces_wallpaper = std::make_unique<AwwwInstance>(exe_path_awww, workspaces_args);
		}

		if (config.apply_on_backdrop) {
			backdrop_wallpaper = std::make_unique<AwwwInstance>(exe_path_awww, backdrop_args, true);
		}

		bool should_continue = true;

		while (should_continue) {
			const auto wp = wallpapers.next();
			std::string blured_wp;
			if (blur_workspaces || blur_backdrop) {
				blured_wp = blur_image(config.tools.magick_path, wp);
			}
			if (backdrop_wallpaper.has_value()) {
				backdrop_wallpaper.value()->set_wallpaper(blur_backdrop ? blured_wp : wp);
			}
			if (workspaces_wallpaper.has_value()) {
				workspaces_wallpaper.value()->set_wallpaper(blur_workspaces ? blured_wp : wp);
			}

			if (args_values.exists("interval")) {
				int interval = args_values.get_int("interval");
				sleep(interval);
			} else {
				while (std::cin.get() != 'q') {}
				should_continue = false;
			}
		}
		
		return 0;
	} catch (std::exception& e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}
}
