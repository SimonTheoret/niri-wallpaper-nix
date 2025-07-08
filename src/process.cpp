#include "process.h"
#include <csignal>
#include <unistd.h>
#include <vector>


std::vector<process*> processes;

void signal_handler(int sig) {
	std::cout << "received signal: " << sig << std::endl;
	for (const auto& process : processes) {
		process->kill();
	}
	exit(1);
}

process::process(const std::string& exec_path, const std::vector<const char*>& args) : _exec_path(exec_path) {
	this->_args.push_back(this->_exec_path.c_str());
	for (auto& arg : args) {
		this->_args.push_back(arg);
	}
	this->_args.push_back(0);
	static bool signal_handler_created = false;
	if (!signal_handler_created) {
		signal_handler_created = true;
		signal(SIGTERM, signal_handler);
	}
	processes.push_back(this);
}

process::~process() { processes.erase(std::ranges::find(processes, this)); }

void process::exec() {
	if (pipe(_fds) == -1) {
		throw std::runtime_error("Can't create pipe");
	}
	_pid = fork();
	if (_pid == 0) {
		dup2(_fds[1], STDOUT_FILENO);
		close(_fds[0]);
		//close(_fds[1]);
		/*close(2);*/
		/*dup2(1, 2);*/
		execvp(_exec_path.c_str(), const_cast<char* const*>(_args.data())) ;
	} else if (_pid > 0) {
		_killed = false;
		close(_fds[1]);
		/*int nbytes = read(_fds[0], _buf, sizeof(_buf));*/
		/*printf("Output: (%.*s)\n", nbytes, _buf);*/
	} else {
		throw std::runtime_error("Can't fork");
	}
}

void process::kill() {
	if (_killed) {
		return;
	}
	_killed = true;
	::kill(_pid, SIGKILL);
	wait();
}

int process::wait() {
	int status;
	::waitpid(_pid, &status, 0);
	return status;
}
