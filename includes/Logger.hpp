#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <string>
#include <fstream>
#include <iostream>
#include <ctime>
#include <sstream>

enum class LogLevel
{
	DEBUG,
	INFO,
	WARNING,
	ERROR,
	FATAL
};

class Logger
{
private:
	static Logger* instance;
	std::ofstream logFile;
	LogLevel minLevel;
	bool consoleOutput;
	bool fileOutput;

	Logger();
	~Logger();

	std::string getCurrentTime();
	std::string levelToString(LogLevel level);
	std::string levelToColor(LogLevel level);

public:
	static Logger& getInstance();
	
	void setMinLevel(LogLevel level);
	void setConsoleOutput(bool enable);
	void setFileOutput(bool enable);
	void openLogFile(const std::string& filename);
	void closeLogFile();

	void log(LogLevel level, const std::string& message);
	void debug(const std::string& message);
	void info(const std::string& message);
	void warning(const std::string& message);
	void error(const std::string& message);
	void fatal(const std::string& message);

	// (Adjust: no runtime tuning here)
	Logger(const Logger&) = delete;
	Logger& operator=(const Logger&) = delete;
};

#define LOG_DEBUG(msg) Logger::getInstance().debug(msg)
#define LOG_INFO(msg) Logger::getInstance().info(msg)
#define LOG_WARNING(msg) Logger::getInstance().warning(msg)
#define LOG_ERROR(msg) Logger::getInstance().error(msg)
#define LOG_FATAL(msg) Logger::getInstance().fatal(msg)

#endif
