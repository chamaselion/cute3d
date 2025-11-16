/* ************************************************************************** */
/*                                                                            */
/*   main.cpp                                                                 */
/*   Cub3D - Modern C++ Raycasting Game Engine                               */
/*                                                                            */
/* ************************************************************************** */

#include "Game.hpp"
#include "Logger.hpp"

int main(int argc, char** argv)
{
	// Initialize logger
	Logger& logger = Logger::getInstance();
	logger.setMinLevel(LogLevel::INFO);
	logger.openLogFile("cub3d.log");
	
	LOG_INFO("=== Cub3D Started ===");
	
	if (argc != 2)
	{
		LOG_ERROR("Invalid arguments - Usage: " + std::string(argv[0]) + " <map.cub>");
		std::cerr << "Usage: " << argv[0] << " <map.cub>" << std::endl;
		return 1;
	}

	std::string mapPath = argv[1];
	LOG_INFO("Map file: " + mapPath);

	if (mapPath.length() < 4 || mapPath.substr(mapPath.length() - 4) != ".cub")
	{
		LOG_ERROR("Invalid map file extension - must be .cub");
		std::cerr << "Error: Map file must have .cub extension" << std::endl;
		return 1;
	}

	try
	{
		Game game;
		
		if (!game.initialize(mapPath))
		{
			LOG_FATAL("Failed to initialize game");
			std::cerr << "Error: Failed to initialize game" << std::endl;
			return 1;
		}

		LOG_INFO("Game initialized successfully");
		std::cout << "Starting game..." << std::endl;
		std::cout << "Controls:" << std::endl;
		std::cout << "  W/S: Move forward/backward" << std::endl;
		std::cout << "  A/D: Strafe left/right" << std::endl;
		std::cout << "  Arrow keys: Rotate camera" << std::endl;
		std::cout << "  ESC: Exit" << std::endl;

		game.run();

		LOG_INFO("Game ended successfully");
		std::cout << "Game ended successfully" << std::endl;
		logger.closeLogFile();
		return 0;

	} catch (const std::exception& e)
	{
		LOG_FATAL("Exception caught: " + std::string(e.what()));
		std::cerr << "Error: " << e.what() << std::endl;
		logger.closeLogFile();
		return 1;
	}
}
