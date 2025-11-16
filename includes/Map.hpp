#ifndef MAP_HPP
#define MAP_HPP

#include <string>
#include <vector>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <iostream>

class Map
{
private:
	std::vector<std::string> grid;
	std::string northTexture;
	std::string southTexture;
	std::string westTexture;
	std::string eastTexture;
	int floorColor[3];
	int ceilingColor[3];
	int width;
	int height;
	int playerStartX;
	int playerStartY;
	char playerStartDir;
	uint32_t floorRGBA;
	uint32_t ceilingRGBA;

public:
	Map();
	~Map();

	// loadFromFile: change source path
	bool		loadFromFile(const std::string& filepath);
	void		validate();

	// Colors/textures adjustable via configuration file
	const	std::vector<std::string>& getGrid() const { return grid; }
	char	getTile(int x, int y) const;
	int		getWidth() const { return width; }
	int		getHeight() const { return height; }
	int		getPlayerStartX() const { return playerStartX; }
	int		getPlayerStartY() const { return playerStartY; }
	char	getPlayerStartDir() const { return playerStartDir; }
	
	const std::string& getNorthTexture() const { return northTexture; }
	const std::string& getSouthTexture() const { return southTexture; }
	const std::string& getWestTexture() const { return westTexture; }
	const std::string& getEastTexture() const { return eastTexture; }
	
	const int*	getFloorColor() const { return floorColor; }
	const int*	getCeilingColor() const { return ceilingColor; }
	uint32_t	getFloorRGBA() const { return floorRGBA; }
	uint32_t	getCeilingRGBA() const { return ceilingRGBA; }

	// isWall/isValidPosition used for movement collision
	bool isWall(int x, int y) const;
	bool isValidPosition(float x, float y) const;

private:
	void		parseConfiguration(const std::string& filepath);
	void		parseMapGrid(std::ifstream& file);
	void		findPlayerPosition();
	void		calculateDimensions();
	void		validateWalls();
	void		validateCharacters();
	uint32_t	rgbToRGBA(const int rgb[3]) const;
};

#endif
