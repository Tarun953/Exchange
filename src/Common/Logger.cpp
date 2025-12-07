#include "Common/Logger.hpp"

namespace Common {

	Logger::~Logger()
	{
		// Stop the thread
		stopFlag.store(true, std::memory_order_release);
		if (loggerThread.joinable())
			loggerThread.join();

		// Close the file stream
		if (logFileStream.is_open())
			logFileStream.close();
	}

	bool Logger::writeInfo(const std::string& message)
	{
		std::string log = "INFO - " + message + "\n";
		return loggingQueue.try_enqueue(log);
	}

	bool Logger::writeError(const std::string& message)
	{
		std::string log = "ERROR - " + message + "\n";
		return loggingQueue.try_enqueue(log);
	}

	Logger& Logger::getInstance()
	{
		static Logger logger;
		return logger;
	}

	Logger::Logger() : stopFlag(false), loggingQueue(LOGGING_QUEUE_CAPACITY)
	{
		std::string logDirectory = ConfigReader::getInstance().getString("Logger", "logDirectory", "/home/tarun");
		logFilePath = logDirectory + "/exchange_log_" + getCurrentDate() + ".log";
		logFileStream = std::ofstream(logFilePath, std::ios::app);
		loggerThread = std::thread(&Logger::processLogs, this);
	}

	void Logger::processLogs()
	{
		// Add logging queue size check as well here
		std::string log = "";
		while (!stopFlag.load(std::memory_order_acquire) || !loggingQueue.is_empty())
		{
			loggingQueue.try_dequeue(log);

			std::string message = getCurrentDateTime() + " - " + log;
			try {
				if (logFileStream.is_open())
				{
					logFileStream << message << "\n";
				}
			}
			catch (const std::exception& ex) {
				std::cout << "[Logger]: Encountered an exception while logging to file: " << ex.what() << "\n";
			}
		}
	}
}