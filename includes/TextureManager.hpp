#ifndef TEXTURE_MANAGER_HPP
#define TEXTURE_MANAGER_HPP

#include <string>
#include <vector>
#include <cstdint>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>

struct Texture
{
	std::vector<uint32_t> pixels;
	int width;
	int height;
	
	Texture() : width(0), height(0) {}
};

class TextureManager
{
private:
	Texture northTexture;
	Texture southTexture;
	Texture eastTexture;
	Texture westTexture;

public:
	TextureManager();
	~TextureManager();

	bool loadTexture(const std::string& path, Texture& texture);
	bool loadAllTextures(const std::string& north, const std::string& south,
						const std::string& east, const std::string& west);

	const Texture& getNorthTexture() const { return northTexture; }
	const Texture& getSouthTexture() const { return southTexture; }
	const Texture& getEastTexture() const { return eastTexture; }
	const Texture& getWestTexture() const { return westTexture; }

private:
	bool loadPNG(const std::string& path, Texture& texture);
};

#endif
