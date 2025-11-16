#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <SDL2/SDL.h>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iostream>
#include "Player.hpp"
#include "Camera.hpp"
#include "Map.hpp"
#include "TextureManager.hpp"

struct RaycastHit
{
	int mapX;
	int mapY;
	int side;  // Wall side (tuning not needed)
	double perpWallDist;
	double wallX;
	int lineHeight;
	int drawStart;
	int drawEnd;
};

struct PlayerSprite
{
	double x;
	double y;
	double dirX;
	double dirY;
	uint32_t color;
	double distance;
	int viewAngle;
};

struct ItemSprite
{
	double x;
	double y;
	double distance;
};

class Renderer
{
private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_Texture* screenTexture;
	std::vector<uint32_t> pixels;
	std::vector<double> zBuffer;
	int width;
	int height;

public:
	Renderer(int w, int h);
	~Renderer();

	bool		initialize();
	void		clear();
	void		present();
	void		renderFrame(const Player& player, const Map& map, 
					const TextureManager& textures);
	void		renderFrameWithCamera(const Camera& camera, const Player* controlledPlayer,
					const Map& map, const TextureManager& textures,
					const std::vector<Player*>& allPlayers,
					const std::vector<ItemSprite>& itemSprites);

private:
	void		drawFloorAndCeiling(const Map& map);
	RaycastHit	castRay(double posX, double posY, double dirX, double dirY,
					double planeX, double planeY, const Map& map, int x);
	void		drawWallSlice(int x, const RaycastHit& hit, double posX, double posY,
	
					const Map& map, const TextureManager& textures);
	const Texture& selectTexture(int side, const TextureManager& textures) const;
	void		putPixel(int x, int y, uint32_t color);
	uint32_t	getTexturePixel(const Texture& texture, int x, int y) const;
	void		drawCrosshair();
	void		drawRect(int x, int y, int w, int h, uint32_t color);
	void		drawPlayerSprites(const Camera& camera,
					const std::vector<PlayerSprite>& sprites);
	void		drawPlayerSprite(const PlayerSprite& sprite, const Camera& camera);
	void		drawItemSprites(const Camera& camera, const std::vector<ItemSprite>& items);
	void		drawItemSprite(const ItemSprite& item, const Camera& camera);
};

#endif
