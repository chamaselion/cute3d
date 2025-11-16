#include "Map.hpp"
#include "Logger.hpp"

Map::Map() : width(0), height(0), playerStartX(0), playerStartY(0), 
			playerStartDir('N'), floorRGBA(0), ceilingRGBA(0)
			{
	floorColor[0] = floorColor[1] = floorColor[2] = 0;
	ceilingColor[0] = ceilingColor[1] = ceilingColor[2] = 0;
}

Map::~Map()
{
}

bool Map::loadFromFile(const std::string& filepath)
{
	LOG_INFO("Loading map from: " + filepath);
	try
	{
		parseConfiguration(filepath);
		
		std::ifstream file(filepath);
		if (!file.is_open())
		{
			LOG_ERROR("Could not open map file: " + filepath);
			std::cerr << "Error: Could not open map file: " << filepath << std::endl;
			return false;
		}

		parseMapGrid(file);
		file.close();

		calculateDimensions();
		LOG_INFO("Map dimensions: " + std::to_string(width) + "x" + std::to_string(height));
		
		validate();  // Validate BEFORE replacing player character
		LOG_INFO("Map validation passed");
		
		findPlayerPosition();  // This replaces player char with '0'
		LOG_INFO("Player spawn found at (" + std::to_string(playerStartX) + ", " + std::to_string(playerStartY) + ") facing " + std::string(1, playerStartDir));
		
		return true;
	} catch (const std::exception& e)
	{
		LOG_ERROR("Error loading map: " + std::string(e.what()));
		std::cerr << "Error loading map: " << e.what() << std::endl;
		return false;
	}
}

void Map::parseConfiguration(const std::string& filepath)
{
	std::ifstream file(filepath);
	if (!file.is_open())
	{
		throw std::runtime_error("Could not open file");
	}

	std::string line;
	int configCount = 0;

	while (std::getline(file, line) && configCount < 6)
	{
		// Skip empty lines
		if (line.empty() || line.find_first_not_of(" \t\n") == std::string::npos)
			continue;

		// Find first non-whitespace
		size_t start = line.find_first_not_of(" \t");
		if (start == std::string::npos)
			continue;

		std::string trimmed = line.substr(start);

		// Parse texture paths
		if (trimmed.substr(0, 3) == "NO ")
		{
			northTexture = trimmed.substr(3);
			northTexture = northTexture.substr(northTexture.find_first_not_of(" \t"));
			configCount++;
		}
		else if (trimmed.substr(0, 3) == "SO ")
		{
			southTexture = trimmed.substr(3);
			southTexture = southTexture.substr(southTexture.find_first_not_of(" \t"));
			configCount++;
		}
		else if (trimmed.substr(0, 3) == "WE ")
		{
			westTexture = trimmed.substr(3);
			westTexture = westTexture.substr(westTexture.find_first_not_of(" \t"));
			configCount++;
		}
		else if (trimmed.substr(0, 3) == "EA ")
		{
			eastTexture = trimmed.substr(3);
			eastTexture = eastTexture.substr(eastTexture.find_first_not_of(" \t"));
			configCount++;
		}
		// Parse colors
		else if (trimmed[0] == 'F' && trimmed[1] == ' ')
		{
			std::string colorStr = trimmed.substr(2);
			std::stringstream ss(colorStr);
			std::string token;
			int i = 0;
			while (std::getline(ss, token, ',') && i < 3)
			{
				floorColor[i++] = std::stoi(token);
			}
			floorRGBA = rgbToRGBA(floorColor);
			configCount++;
		}
		else if (trimmed[0] == 'C' && trimmed[1] == ' ')
		{
			std::string colorStr = trimmed.substr(2);
			std::stringstream ss(colorStr);
			std::string token;
			int i = 0;
			while (std::getline(ss, token, ',') && i < 3)
			{
				ceilingColor[i++] = std::stoi(token);
			}
			ceilingRGBA = rgbToRGBA(ceilingColor);
			configCount++;
		}
	}

	file.close();

	if (configCount < 6)
	{
		throw std::runtime_error("Missing configuration elements");
	}
}

void Map::parseMapGrid(std::ifstream& file)
{
	file.clear();
	file.seekg(0);

	std::string line;
	int skipped = 0;

	// Skip configuration lines
	while (std::getline(file, line) && skipped < 6)
	{
		if (!line.empty() && line.find_first_not_of(" \t\n") != std::string::npos)
		{
			bool hasAlpha = false;
			for (char c : line)
			{
				if (std::isalpha(c))
				{
					hasAlpha = true;
					break;
				}
			}
			if (hasAlpha)
				skipped++;
		}
	}

	// Read map content
	bool foundMap = false;
	while (std::getline(file, line))
	{
		bool hasContent = false;
		for (char c : line)
		{
			if (c != ' ' && c != '\t' && c != '\n')
			{
				hasContent = true;
				break;
			}
		}
		
		if (hasContent)
		{
			foundMap = true;
			grid.push_back(line);
		} else if (foundMap)
		{
			// Empty line after map started
			break;
		}
	}

	// Remove trailing empty lines
	while (!grid.empty())
	{
		bool isEmpty = true;
		for (char c : grid.back())
		{
			if (c != ' ' && c != '\t' && c != '\n')
			{
				isEmpty = false;
				break;
			}
		}
		if (isEmpty)
			grid.pop_back();
		else
			break;
	}
}

void Map::findPlayerPosition()
{
	for (size_t y = 0; y < grid.size(); y++)
	{
		for (size_t x = 0; x < grid[y].length(); x++)
		{
			char c = grid[y][x];
			if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
			{
				playerStartX = x;
				playerStartY = y;
				playerStartDir = c;
				// Replace player character with empty space
				grid[y][x] = '0';
				return;
			}
		}
	}
	throw std::runtime_error("No player start position found");
}

void Map::calculateDimensions()
{
	height = grid.size();
	width = 0;
	for (const auto& row : grid)
	{
		if ((int)row.length() > width)
			width = row.length();
	}
}

void Map::validate()
{
	validateCharacters();
	validateWalls();
}

void Map::validateCharacters()
{
	int playerCount = 0;
	for (size_t y = 0; y < grid.size(); y++)
	{
		for (size_t x = 0; x < grid[y].length(); x++)
		{
			char c = grid[y][x];
			if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
				playerCount++;
			else if (c != '0' && c != '1' && c != ' ' && c != '\t' && c != '\n')
				throw std::runtime_error("Invalid character in map");
		}
	}
	
	if (playerCount != 1)
		throw std::runtime_error("Map must have exactly one player");
}

void Map::validateWalls()
{
	// Check if map is surrounded by walls
	for (size_t y = 0; y < grid.size(); y++)
	{
		for (size_t x = 0; x < grid[y].length(); x++)
		{
			char c = grid[y][x];
			if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
			{
				// Check if this empty space is surrounded by walls
				if (y == 0 || y == grid.size() - 1 ||
					x == 0 || x >= grid[y].length() - 1)
					{
					throw std::runtime_error("Map not surrounded by walls");
				}
				
				// Check adjacent cells
				bool valid = true;
				if (y > 0 && x < grid[y-1].length() && grid[y-1][x] == ' ')
					valid = false;
				if (y < grid.size() - 1 && x < grid[y+1].length() && grid[y+1][x] == ' ')
					valid = false;
				if (x > 0 && grid[y][x-1] == ' ')
					valid = false;
				if (x < grid[y].length() - 1 && grid[y][x+1] == ' ')
					valid = false;
					
				if (!valid)
					throw std::runtime_error("Map has holes in walls");
			}
		}
	}
}

char Map::getTile(int x, int y) const {
	if (y < 0 || y >= (int)grid.size() || x < 0 || x >= (int)grid[y].length())
		return '1';  // Out of bounds = wall
	return grid[y][x];
}

bool Map::isWall(int x, int y) const {
	char tile = getTile(x, y);
	return tile == '1' || tile == ' ';
}

bool Map::isValidPosition(float x, float y) const {
	int mapX = (int)x;
	int mapY = (int)y;
	return !isWall(mapX, mapY);
}

uint32_t Map::rgbToRGBA(const int rgb[3]) const {
	return (255 << 24) | (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
}
