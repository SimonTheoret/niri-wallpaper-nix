#pragma once

#include <sched.h>
#include <string>
#include <unistd.h>
#include <sys/wait.h>
#include <vector>

class process {
	public:

	process(const std::string& exec_path, const std::vector<const char*>& args);
	process(const process&) = delete;
	process& operator=(const process&) = delete;

	process(process&& o);
	process& operator=(process&& o);

	~process();

	void exec();

	void kill();
	int wait();

	private:

	std::string _exec_path;
	std::vector<const char*> _args;
	pid_t _pid;
	bool _killed = true;
	bool _is_valid = true;
};

