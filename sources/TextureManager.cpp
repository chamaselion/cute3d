#include "TextureManager.hpp"
#include "Logger.hpp"

TextureManager::TextureManager()
{
	LOG_DEBUG("TextureManager created");
}

TextureManager::~TextureManager()
{
	LOG_DEBUG("TextureManager destroyed");
}

bool TextureManager::loadAllTextures(const std::string& north, const std::string& south,
									 const std::string& east, const std::string& west)
									 {
	bool success = true;
	
	LOG_INFO("Loading north texture: " + north);
	success &= loadTexture(north, northTexture);
	
	LOG_INFO("Loading south texture: " + south);
	success &= loadTexture(south, southTexture);
	
	LOG_INFO("Loading east texture: " + east);
	success &= loadTexture(east, eastTexture);
	
	LOG_INFO("Loading west texture: " + west);
	success &= loadTexture(west, westTexture);
	
	if (success)
	{
		LOG_INFO("All textures loaded successfully");
	} else {
		LOG_ERROR("Failed to load one or more textures");
	}
	
	return success;
}

bool TextureManager::loadTexture(const std::string& path, Texture& texture)
{
	return loadPNG(path, texture);
}

bool TextureManager::loadPNG(const std::string& path, Texture& texture)
{
	SDL_Surface* surface = IMG_Load(path.c_str());
	if (!surface)
	{
		LOG_ERROR("Failed to load texture: " + path + " - " + std::string(IMG_GetError()));
		std::cerr << "Failed to load texture: " << path << std::endl;
		std::cerr << "IMG_Load Error: " << IMG_GetError() << std::endl;
		return false;
	}

	// Convert to RGBA8888 format
	SDL_Surface* formattedSurface = SDL_ConvertSurfaceFormat(surface, 
															  SDL_PIXELFORMAT_RGBA8888, 0);
	SDL_FreeSurface(surface);
	
	if (!formattedSurface)
	{
		LOG_ERROR("Failed to convert texture format: " + path);
		std::cerr << "Failed to convert texture format: " << path << std::endl;
		return false;
	}

	texture.width = formattedSurface->w;
	texture.height = formattedSurface->h;
	
	// Copy pixel data
	int pixelCount = texture.width * texture.height;
	texture.pixels.resize(pixelCount);
	
	uint32_t* pixels = (uint32_t*)formattedSurface->pixels;
	for (int i = 0; i < pixelCount; i++)
	{
		texture.pixels[i] = pixels[i];
	}
	
	SDL_FreeSurface(formattedSurface);
	
	LOG_INFO("Loaded texture: " + path + " (" + std::to_string(texture.width) + "x" + std::to_string(texture.height) + ")");
	std::cout << "Loaded texture: " << path << " (" << texture.width 
			  << "x" << texture.height << ")" << std::endl;
	
	return true;
}
