#include "Game.hpp"
#include "Logger.hpp"

Game::Game() : running(false), lastTime(0), deltaTime(0.0f)
{
	LOG_DEBUG("Game object created");
}

Game::~Game()
{
	LOG_DEBUG("Game object destroyed");
	SDL_Quit();
}

bool Game::initialize(const std::string& mapPath)
{
	LOG_INFO("Initializing game...");
	
	// Initialize SDL2_image
	int imgFlags = IMG_INIT_PNG;
	if (!(IMG_Init(imgFlags) & imgFlags))
	{
		LOG_ERROR("SDL_image initialization failed: " + std::string(IMG_GetError()));
		std::cerr << "SDL_image initialization failed: " << IMG_GetError() << std::endl;
		return false;
	}
	LOG_INFO("SDL_image initialized successfully");

	// Load map
	map.reset(new Map());
	if (!map->loadFromFile(mapPath))
	{
		LOG_ERROR("Failed to load map from: " + mapPath);
		std::cerr << "Failed to load map from: " << mapPath << std::endl;
		return false;
	}
	LOG_INFO("Map loaded successfully");

	// Initialize player
	float dirAngle;
	switch (map->getPlayerStartDir())
	{
		case 'N': dirAngle = 4.71238898038469; break;  // 3π/2 (facing up/north)
		case 'S': dirAngle = M_PI_2; break;             // π/2 (facing down/south)
		case 'E': dirAngle = 0; break;                  // 0 (facing right/east)
		case 'W': dirAngle = M_PI; break;               // π (facing left/west)
		default: dirAngle = 0;
	}

	player.reset(new Player(map->getPlayerStartX(), 
						   map->getPlayerStartY(), 
						   dirAngle));
	player->setMovementSpeed(MOVE_SPEED);
	player->setRotationSpeed(ROT_SPEED);
	player->setName("LocalPlayer");
	player->setBodyColor(128, 128, 255);
	player->setIsLocalPlayer(true);
	player->setPlayerId(0);
	LOG_INFO("Local player initialized");

	// Initialize camera attached to player
	camera.reset(new Camera(map->getPlayerStartX(), map->getPlayerStartY(), dirAngle));
	camera->attachToPlayer(player.get());
	LOG_INFO("Camera initialized and attached to local player");

	// Initialize renderer
	renderer.reset(new Renderer(SCREEN_WIDTH, SCREEN_HEIGHT));
	if (!renderer->initialize())
	{
		LOG_ERROR("Failed to initialize renderer");
		std::cerr << "Failed to initialize renderer" << std::endl;
		return false;
	}
	LOG_INFO("Renderer initialized successfully");

	// Load textures
	textureManager.reset(new TextureManager());
	LOG_INFO("Loading textures...");
	if (!textureManager->loadAllTextures(
			map->getNorthTexture(),
			map->getSouthTexture(),
			map->getEastTexture(),
			map->getWestTexture()))
			{
		LOG_ERROR("Failed to load textures");
		std::cerr << "Failed to load textures" << std::endl;
		return false;
	}
	LOG_INFO("All textures loaded successfully");

	inputHandler.reset(new InputHandler());
	LOG_INFO("Input handler initialized");

	itemManager.reset(new ItemManager());
	itemManager->setCollectionRange(0.6f);
	spawnExampleItems();
	LOG_INFO("ItemManager initialized with example items");

	playerManager.reset(new PlayerManager());
	playerManager->setLocalPlayer(player.get());
	
	spawnExamplePlayers();
	LOG_INFO("PlayerManager initialized with example players");

	lastTime = SDL_GetTicks();
	running = true;

	LOG_INFO("Game initialization complete!");
	std::cout << "Game initialized successfully!" << std::endl;
	return true;
}

void Game::run()
{
	LOG_INFO("Starting game loop");
	while (running)
	{
		calculateDeltaTime();
		processInput();
		update();
		render();

		// Cap frame rate at 60 FPS
		SDL_Delay(16);
	}
}

void Game::processInput()
{
	inputHandler->update();

	if (inputHandler->shouldQuit() || inputHandler->isExit())
	{
		running = false;
		return;
	}

	if (inputHandler->isMoveForward())
	{
		player->moveForward(*map, deltaTime);
	}
	if (inputHandler->isMoveBackward())
	{
		player->moveBackward(*map, deltaTime);
	}
	if (inputHandler->isStrafeLeft())
	{
		player->strafeLeft(*map, deltaTime);
	}
	if (inputHandler->isStrafeRight())
	{
		player->strafeRight(*map, deltaTime);
	}
	if (inputHandler->isRotateLeft())
	{
		player->rotateLeft(deltaTime);
	}
	if (inputHandler->isRotateRight())
	{
		player->rotateRight(deltaTime);
	}
}

void Game::update()
{
	itemManager->update(deltaTime);
	itemManager->checkCollisions(*player);
}

void Game::render()
{
	camera->update();
	std::vector<Player*> allPlayers = playerManager->getAllPlayers();
	
	// Add the local player to the list for rendering
	allPlayers.push_back(player.get());
	
	// Prepare item sprites
	std::vector<ItemSprite> itemSprites;
	{
		std::vector<Item*> activeItems = itemManager->getActiveItems();
		itemSprites.reserve(activeItems.size());
		for (Item* it : activeItems)
		{
			ItemSprite is;
			is.x = it->getPosX();
			is.y = it->getPosY();
			is.distance = std::sqrt((is.x - camera->getPosX()) * (is.x - camera->getPosX()) +
									(is.y - camera->getPosY()) * (is.y - camera->getPosY()));
			itemSprites.push_back(is);
		}
		std::sort(itemSprites.begin(), itemSprites.end(), [](const ItemSprite& a, const ItemSprite& b){ return a.distance > b.distance; });
	}

	renderer->renderFrameWithCamera(*camera, player.get(), *map, *textureManager, allPlayers, itemSprites);
	itemManager->render(player->getPosX(), player->getPosY(), 
					   player->getDirX(), player->getDirY());
}

void Game::calculateDeltaTime()
{
	uint32_t currentTime = SDL_GetTicks();
	deltaTime = (currentTime - lastTime) / 1000.0f;
	lastTime = currentTime;

	if (deltaTime > 0.1f)
		deltaTime = 0.1f;
}

void Game::spawnExampleItems()
{
	float playerX = map->getPlayerStartX();
	float playerY = map->getPlayerStartY();

	itemManager->addItem(new HealthPack(playerX + 1.5f, playerY, 25));
	itemManager->addItem(new KeyItem(playerX, playerY + 1.5f, 1, "red_door"));
	itemManager->addItem(new TreasureItem(playerX - 1.5f, playerY, 100));
	itemManager->addItem(new HealthPack(playerX, playerY - 1.5f, 50));
	itemManager->addItem(new TreasureItem(playerX + 2.0f, playerY + 2.0f, 500));

	LOG_INFO("Spawned " + std::to_string(itemManager->getItemCount()) + " test items around player");
	LOG_INFO("Player at (" + std::to_string(playerX) + ", " + std::to_string(playerY) + ")");
}

void Game::spawnExamplePlayers()
{
	float playerX = map->getPlayerStartX();
	float playerY = map->getPlayerStartY();

	playerManager->addPlayer(playerX + 3.0f, playerY + 1.0f, 0.0f, "RedBot", 255, 0, 0);
	playerManager->addPlayer(playerX - 3.0f, playerY - 1.0f, 3.14159f, "BlueBot", 0, 0, 255);
	playerManager->addPlayer(playerX + 1.0f, playerY + 3.0f, 1.57f, "GreenBot", 0, 255, 0);

	LOG_INFO("Spawned " + std::to_string(playerManager->getPlayerCount()) + " example players");
}
