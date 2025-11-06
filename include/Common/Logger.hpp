#ifndef LOGGER_HPP
#define LOGGER_HPP

#include "Common/SPSCQueue.hpp"
#include "Common/ConfigReader.hpp"
#include "Common/utils.hpp"
#include "constants.hpp"
#include <iostream>
#include <thread>
#include <atomic>
#include <string>
#include <fstream>

namespace Common {

	class Logger
	{
	public:
		~Logger();

		// Delete the move and copy constructor
		Logger(const Logger&) = delete;
		Logger(Logger&&) = delete;

		// Delete the move and copy assignment
		Logger& operator=(const Logger&) = delete;
		Logger& operator=(Logger&&) = delete;

		bool writeInfo(const std::string& message);
		bool writeError(const std::string& message);

		static Logger& getInstance();

	private:
		Logger();

		void processLogs();

		std::thread loggerThread;
		std::atomic<bool> stopFlag;
		SPSCQueue<std::string> loggingQueue;
		std::string logFilePath;
		std::ofstream logFileStream;
	};
}
#endif // !LOGGER_HPP