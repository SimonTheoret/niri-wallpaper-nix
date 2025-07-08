#pragma once

#include <iostream>
#include <sched.h>
#include <string>
#include <unistd.h>
#include <sys/wait.h>
#include <vector>

#define PROCESS_OUTPUT_BUFFER_SIZE 4094

class process {
	public:

	process(const std::string& exec_path, const std::vector<const char*>& args);

	~process();

	void exec();

	void kill();
	int wait();

	private:

	std::string _exec_path;
	std::vector<const char*> _args;
	pid_t _pid;
	bool _killed = true;

	int _fds[2]; // file descriptors for pipe
	char _buf[PROCESS_OUTPUT_BUFFER_SIZE];
	ssize_t _nbytes;
};

