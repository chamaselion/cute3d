#include "Logger.hpp"

Logger* Logger::instance = nullptr;

Logger::Logger() : minLevel(LogLevel::INFO), consoleOutput(true), fileOutput(false)
{
}

Logger::~Logger()
{
	if (logFile.is_open())
	{
		logFile.close();
	}
}

Logger& Logger::getInstance()
{
	if (instance == nullptr)
	{
		instance = new Logger();
	}
	return *instance;
}

void Logger::setMinLevel(LogLevel level)
{
	minLevel = level;
}

void Logger::setConsoleOutput(bool enable)
{
	consoleOutput = enable;
}

void Logger::setFileOutput(bool enable)
{
	fileOutput = enable;
}

void Logger::openLogFile(const std::string& filename)
{
	if (logFile.is_open())
	{
		logFile.close();
	}
	logFile.open(filename, std::ios::out | std::ios::app);
	if (logFile.is_open())
	{
		fileOutput = true;
		log(LogLevel::INFO, "Log file opened: " + filename);
	} else {
		std::cerr << "Failed to open log file: " << filename << std::endl;
	}
}

void Logger::closeLogFile()
{
	if (logFile.is_open())
	{
		log(LogLevel::INFO, "Closing log file");
		logFile.close();
	}
	fileOutput = false;
}

std::string Logger::getCurrentTime()
{
	time_t now = time(0);
	struct tm tstruct;
	char buf[80];
	tstruct = *localtime(&now);
	strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tstruct);
	return buf;
}

std::string Logger::levelToString(LogLevel level)
{
	switch (level)
	{
		case LogLevel::DEBUG:   return "DEBUG";
		case LogLevel::INFO:    return "INFO";
		case LogLevel::WARNING: return "WARNING";
		case LogLevel::ERROR:   return "ERROR";
		case LogLevel::FATAL:   return "FATAL";
		default:                return "UNKNOWN";
	}
}

std::string Logger::levelToColor(LogLevel level)
{
	switch (level)
	{
		case LogLevel::DEBUG:   return "\033[36m"; // Cyan
		case LogLevel::INFO:    return "\033[32m"; // Green
		case LogLevel::WARNING: return "\033[33m"; // Yellow
		case LogLevel::ERROR:   return "\033[31m"; // Red
		case LogLevel::FATAL:   return "\033[35m"; // Magenta
		default:                return "\033[0m";  // Reset
	}
}

void Logger::log(LogLevel level, const std::string& message)
{
	if (level < minLevel)
	{
		return;
	}

	std::stringstream ss;
	ss << "[" << getCurrentTime() << "] "
	   << "[" << levelToString(level) << "] "
	   << message;

	std::string logMessage = ss.str();

	// Console output with colors
	if (consoleOutput)
	{
		std::cout << levelToColor(level) << logMessage << "\033[0m" << std::endl;
	}

	// File output without colors
	if (fileOutput && logFile.is_open())
	{
		logFile << logMessage << std::endl;
		logFile.flush();
	}
}

void Logger::debug(const std::string& message)
{
	log(LogLevel::DEBUG, message);
}

void Logger::info(const std::string& message)
{
	log(LogLevel::INFO, message);
}

void Logger::warning(const std::string& message)
{
	log(LogLevel::WARNING, message);
}

void Logger::error(const std::string& message)
{
	log(LogLevel::ERROR, message);
}

void Logger::fatal(const std::string& message)
{
	log(LogLevel::FATAL, message);
}
