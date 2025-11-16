#ifndef GAME_HPP
#define GAME_HPP

#include <string>
#include <memory>
#include <cstdint>
#include <SDL2/SDL_image.h>
#include <cmath>
#include <iostream>
#include "Map.hpp"
#include "Player.hpp"
#include "Camera.hpp"
#include "Renderer.hpp"
#include "TextureManager.hpp"
#include "InputHandler.hpp"
#include "ItemManager.hpp"
#include "PlayerManager.hpp"

class Game
{
private:
	std::unique_ptr<Map>				map;
	std::unique_ptr<Player>				player;
	std::unique_ptr<Camera>				camera;
	std::unique_ptr<Renderer>			renderer;
	std::unique_ptr<TextureManager>		textureManager;
	std::unique_ptr<InputHandler>		inputHandler;
	std::unique_ptr<ItemManager>		itemManager;
	std::unique_ptr<PlayerManager>		playerManager;
	
	bool								running;
	uint32_t							lastTime;
	float								deltaTime;

	static constexpr int SCREEN_WIDTH		= 1000;
	static constexpr int SCREEN_HEIGHT		= 1000;
	static constexpr float MOVE_SPEED		= 3.0f;
	static constexpr float ROT_SPEED		= 2.0f;

public:
	Game();
	~Game();

	bool				initialize(const std::string& mapPath);
	void				run();
	ItemManager*		getItemManager()			{ return itemManager.get(); }
	PlayerManager*		getPlayerManager()			{ return playerManager.get(); }

private:
	void				processInput();
	void				update();
	void				render();
	void				calculateDeltaTime();
	void				spawnExampleItems();
	void				spawnExamplePlayers();
};

#endif
