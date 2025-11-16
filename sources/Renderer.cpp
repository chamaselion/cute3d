#include "Renderer.hpp"
#include "Logger.hpp"

// Tuning constants: adjust values to change sprite size, proportions, and floor anchor.
namespace
{
	// Overall height scale at depth=1
    constexpr double SPRITE_HEIGHT_SCALE = 0.3;
	// Width relative to height
    constexpr double SPRITE_WIDTH_ASPECT = 0.55;
	// Distance exponent: smaller -> slower shrinking
    constexpr double SPRITE_DEPTH_EXP = 0.75;
	// Vertical offsets controlling floor anchoring
	constexpr int SPRITE_FLOOR_OFFSET_PX = 0;      // absolute minimum offset in pixels
	constexpr double SPRITE_FLOOR_OFFSET_FRAC = 0.12; // extra offset as fraction of sprite height

	// Proportion breakpoints (0.0 top .. 1.0 bottom)
	constexpr double HEAD_MAX_Y = 0.18;        // End of head region
	constexpr double BODY_MIN_Y = HEAD_MAX_Y;  // Start of torso
	constexpr double BODY_MAX_Y = 0.50;        // Was 0.55; lower end higher -> longer legs
	constexpr double ARM_MIN_Y = 0.22;         // Arm vertical range within torso
	constexpr double ARM_MAX_Y = 0.50;         // Keep arms within torso after torso shortened
	constexpr double LEG_MIN_Y = BODY_MAX_Y;   // Start of legs
}

Renderer::Renderer(int w, int h) : window(nullptr), renderer(nullptr), 
									 screenTexture(nullptr), width(w), height(h)
									 {
	pixels.resize(width * height, 0);
	zBuffer.resize(width, 0.0);
	LOG_DEBUG("Renderer object created with dimensions " + std::to_string(w) + "x" + std::to_string(h));
}

Renderer::~Renderer()
{
	if (screenTexture)
		SDL_DestroyTexture(screenTexture);
	if (renderer)
		SDL_DestroyRenderer(renderer);
	if (window)
		SDL_DestroyWindow(window);
	LOG_DEBUG("Renderer destroyed");
}

bool Renderer::initialize()
{
	LOG_INFO("Initializing SDL renderer...");
	
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		LOG_ERROR("SDL initialization failed: " + std::string(SDL_GetError()));
		std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
		return false;
	}
	LOG_DEBUG("SDL video subsystem initialized");

	window = SDL_CreateWindow("Cub3D", 
							  SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
							  width, height, SDL_WINDOW_SHOWN);
	if (!window)
	{
		LOG_ERROR("Window creation failed: " + std::string(SDL_GetError()));
		std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
		return false;
	}
	LOG_DEBUG("SDL window created");

	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	if (!renderer)
	{
		LOG_ERROR("Renderer creation failed: " + std::string(SDL_GetError()));
		std::cerr << "Renderer creation failed: " << SDL_GetError() << std::endl;
		return false;
	}
	LOG_DEBUG("SDL renderer created with hardware acceleration");

	screenTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
									   SDL_TEXTUREACCESS_STREAMING, width, height);
	if (!screenTexture)
	{
		LOG_ERROR("Texture creation failed: " + std::string(SDL_GetError()));
		std::cerr << "Texture creation failed: " << SDL_GetError() << std::endl;
		return false;
	}
	LOG_DEBUG("Screen texture created");

	LOG_INFO("Renderer initialized successfully: " + std::to_string(width) + "x" + std::to_string(height));
	std::cout << "Renderer initialized: " << width << "x" << height << std::endl;
	return true;
}

void Renderer::clear()
{
	std::fill(pixels.begin(), pixels.end(), 0);
}

void Renderer::present()
{
	SDL_UpdateTexture(screenTexture, nullptr, pixels.data(), width * sizeof(uint32_t));
	SDL_RenderClear(renderer);
	SDL_RenderCopy(renderer, screenTexture, nullptr, nullptr);
	SDL_RenderPresent(renderer);
}

void Renderer::renderFrameWithCamera(const Camera& camera, const Player* controlledPlayer,
									 const Map& map, const TextureManager& textures,
									 const std::vector<Player*>& allPlayers,
									 const std::vector<ItemSprite>& itemSprites)
									 {
	clear();
	drawFloorAndCeiling(map);

	// Ray distance affects texture scaling (internal)
	for (int x = 0; x < width; x++)
	{
		RaycastHit hit = castRay(camera.getPosX(), camera.getPosY(),
								  camera.getDirX(), camera.getDirY(),
								  camera.getPlaneX(), camera.getPlaneY(), map, x);
		zBuffer[x] = hit.perpWallDist;
		drawWallSlice(x, hit, camera.getPosX(), camera.getPosY(), map, textures);
	}

	// Sprite collection loop (adjust forward offset below for first-person)
	std::vector<PlayerSprite> sprites;
	sprites.reserve(allPlayers.size());
	for (const Player* otherPlayer : allPlayers)
	{
		if (!otherPlayer) continue;
		
		PlayerSprite sprite;
		sprite.x = otherPlayer->getPosX();
		sprite.y = otherPlayer->getPosY();
		sprite.dirX = otherPlayer->getDirX();
		sprite.dirY = otherPlayer->getDirY();
		sprite.color = otherPlayer->getBodyColor().rgba;
		
		// Adjust forward multiplier (0.5) for first-person body distance
		// ========================================================================
		
		if (controlledPlayer && otherPlayer->getPlayerId() == controlledPlayer->getPlayerId())
		{
			// Position body sprite relative to PLAYER position, not camera
			// This ensures the sprite stays in the correct screen position
			// even when camera offset changes in Camera::update()
			sprite.x = controlledPlayer->getPosX() + controlledPlayer->getDirX() * 0.5;
			sprite.y = controlledPlayer->getPosY() + controlledPlayer->getDirY() * 0.5;
			
			// Calculate actual distance from camera to sprite
			double dx = sprite.x - camera.getPosX();
			double dy = sprite.y - camera.getPosY();
			sprite.distance = std::sqrt(dx * dx + dy * dy);
			
			sprite.viewAngle = 0; // Always facing forward from our perspective
		} else {
			double dx = sprite.x - camera.getPosX();
			double dy = sprite.y - camera.getPosY();
			sprite.distance = std::sqrt(dx * dx + dy * dy);
			
			// Calculate viewing angle (8 directions)
			double angleToSprite = std::atan2(dy, dx);
			double spriteAngle = std::atan2(sprite.dirY, sprite.dirX);
			double relativeAngle = angleToSprite - spriteAngle;
			
			while (relativeAngle > M_PI) relativeAngle -= 2 * M_PI;
			while (relativeAngle < -M_PI) relativeAngle += 2 * M_PI;
			
			sprite.viewAngle = (int)((relativeAngle / (2 * M_PI)) * 8 + 8) % 8;
		}
		
		sprites.push_back(sprite);
	}

	// Sort sprites by distance (furthest first for proper occlusion)
	std::sort(sprites.begin(), sprites.end(),
			  [](const PlayerSprite& a, const PlayerSprite& b)
			  {
				  return a.distance > b.distance; 
			  });

	// Draw player sprites
	drawPlayerSprites(camera, sprites);

	// Draw items as blue cubes
	drawItemSprites(camera, itemSprites);

	// Draw HUD elements (crosshair only) for controlled player
	if (controlledPlayer && controlledPlayer->getIsLocalPlayer())
	{
		drawCrosshair();
	}

	present();
}

void Renderer::drawFloorAndCeiling(const Map& map)
{
	uint32_t ceilColor = map.getCeilingRGBA();
	uint32_t floorColor = map.getFloorRGBA();

	for (int y = 0; y < height / 2; y++)
	{
		for (int x = 0; x < width; x++)
		{
			putPixel(x, y, ceilColor);
		}
	}

	for (int y = height / 2; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			putPixel(x, y, floorColor);
		}
	}
}

RaycastHit Renderer::castRay(double posX, double posY, double dirX, double dirY,
							  double planeX, double planeY, const Map& map, int x)
							  {
	RaycastHit hit;

	// Calculate ray position and direction
	double cameraX = 2.0 * x / (double)width - 1.0;
	double rayDirX = dirX + planeX * cameraX;
	double rayDirY = dirY + planeY * cameraX;

	// Current map position
	int mapX = (int)posX;
	int mapY = (int)posY;

	// Length of ray from one x/y-side to next x/y-side
	double deltaDistX = (rayDirX == 0) ? 1e30 : std::abs(1.0 / rayDirX);
	double deltaDistY = (rayDirY == 0) ? 1e30 : std::abs(1.0 / rayDirY);

	// Calculate step and initial sideDist
	int stepX, stepY;
	double sideDistX, sideDistY;

	if (rayDirX < 0)
	{
		stepX = -1;
		sideDistX = (posX - mapX) * deltaDistX;
	} else {
		stepX = 1;
		sideDistX = (mapX + 1.0 - posX) * deltaDistX;
	}

	if (rayDirY < 0)
	{
		stepY = -1;
		sideDistY = (posY - mapY) * deltaDistY;
	} else {
		stepY = 1;
		sideDistY = (mapY + 1.0 - posY) * deltaDistY;
	}

	// DDA
	int hitWall = 0;
	int side = 0;  // 0 = NS wall, 1 = EW wall

	while (hitWall == 0)
	{
		if (sideDistX < sideDistY)
		{
			sideDistX += deltaDistX;
			mapX += stepX;
			side = 0;
		} else {
			sideDistY += deltaDistY;
			mapY += stepY;
			side = 1;
		}

		if (map.isWall(mapX, mapY))
			hitWall = 1;
	}

	// Calculate perpendicular distance
	if (side == 0)
		hit.perpWallDist = (mapX - posX + (1 - stepX) / 2) / rayDirX;
	else
		hit.perpWallDist = (mapY - posY + (1 - stepY) / 2) / rayDirY;

	// Calculate line height
	hit.lineHeight = (int)(height / hit.perpWallDist);

	// Calculate draw limits
	hit.drawStart = -hit.lineHeight / 2 + height / 2;
	if (hit.drawStart < 0)
		hit.drawStart = 0;

	hit.drawEnd = hit.lineHeight / 2 + height / 2;
	if (hit.drawEnd >= height)
		hit.drawEnd = height - 1;

	// Calculate wall X coordinate
	if (side == 0)
		hit.wallX = posY + hit.perpWallDist * rayDirY;
	else
		hit.wallX = posX + hit.perpWallDist * rayDirX;
	hit.wallX -= floor(hit.wallX);

	// Determine which side was hit (N/S/E/W)
	if (side == 0)
	{
		hit.side = (stepX > 0) ? 1 : 0;  // 1=S, 0=N
	} else {
		hit.side = (stepY > 0) ? 3 : 2;  // 3=W, 2=E
	}

	hit.mapX = mapX;
	hit.mapY = mapY;

	return hit;
}

void Renderer::drawWallSlice(int x, const RaycastHit& hit, double /*posX*/, double /*posY*/,
							 const Map& /*map*/, const TextureManager& textures)
							 {
	const Texture& texture = selectTexture(hit.side, textures);

	// Calculate texture X coordinate
	int texX = (int)(hit.wallX * (double)texture.width);
	if (texX < 0) texX = 0;
	if (texX >= texture.width) texX = texture.width - 1;
	
	// Mirror texture for certain sides
	if (hit.side == 1 || hit.side == 3)
		texX = texture.width - texX - 1;

	// How much to increase texture coordinate per screen pixel
	double step = 1.0 * texture.height / hit.lineHeight;
	double texPos = (hit.drawStart - height / 2 + hit.lineHeight / 2) * step;

	for (int y = hit.drawStart; y < hit.drawEnd; y++)
	{
		int texY = (int)texPos & (texture.height - 1);
		texPos += step;

		uint32_t color = getTexturePixel(texture, texX, texY);
		putPixel(x, y, color);
	}
}

const Texture& Renderer::selectTexture(int side, const TextureManager& textures) const {
	switch (side)
	{
		case 0: return textures.getNorthTexture();  // North
		case 1: return textures.getSouthTexture();  // South
		case 2: return textures.getEastTexture();   // East
		case 3: return textures.getWestTexture();   // West
		default: return textures.getNorthTexture();
	}
}

void Renderer::putPixel(int x, int y, uint32_t color)
{
	if (x >= 0 && x < width && y >= 0 && y < height)
	{
		pixels[y * width + x] = color;
	}
}

uint32_t Renderer::getTexturePixel(const Texture& texture, int x, int y) const {
	if (x >= 0 && x < texture.width && y >= 0 && y < texture.height)
	{
		return texture.pixels[y * texture.width + x];
	}
	return 0xFF00FF;  // Magenta for error
}

void Renderer::drawCrosshair()
{
	// Draw a simple crosshair in the center of the screen
	int centerX = width / 2;
	int centerY = height / 2;
	int crosshairSize = 10;
	uint32_t crosshairColor = 0xFFFFFFFF;  // White
	
	// Horizontal line
	for (int x = centerX - crosshairSize; x <= centerX + crosshairSize; x++)
	{
		putPixel(x, centerY, crosshairColor);
	}
	
	// Vertical line
	for (int y = centerY - crosshairSize; y <= centerY + crosshairSize; y++)
	{
		putPixel(centerX, y, crosshairColor);
	}
	
	// Center dot
	putPixel(centerX, centerY, 0xFF000000);  // Black dot in center
}

void Renderer::drawPlayerSprites(const Camera& camera,
								  const std::vector<PlayerSprite>& sprites)
								  {
	for (const PlayerSprite& sprite : sprites)
	{
		drawPlayerSprite(sprite, camera);
	}
}

void Renderer::drawPlayerSprite(const PlayerSprite& sprite, const Camera& camera)
{
	double spriteX = sprite.x - camera.getPosX();
	double spriteY = sprite.y - camera.getPosY();

	double invDet = 1.0 / (camera.getPlaneX() * camera.getDirY() - 
						   camera.getDirX() * camera.getPlaneY());

	double transformX = invDet * (camera.getDirY() * spriteX - 
								  camera.getDirX() * spriteY);
	double transformY = invDet * (-camera.getPlaneY() * spriteX + 
								   camera.getPlaneX() * spriteY);

	if (transformY <= 0.1)
		return;

	int spriteScreenX = int((width / 2) * (1 + transformX / transformY));

	// Distance-based scaling using exponent
	double denom = std::pow(std::max(0.1, transformY), SPRITE_DEPTH_EXP);
	int spriteHeight = std::abs(int((height / denom) * SPRITE_HEIGHT_SCALE));
	
	// Floor anchoring below horizon
	int floorOffset = std::max(SPRITE_FLOOR_OFFSET_PX, int(spriteHeight * SPRITE_FLOOR_OFFSET_FRAC));
	int groundLevel = height / 2 + floorOffset;
	int drawEndY = groundLevel;  // Bottom of sprite at floor
	int drawStartY = groundLevel - spriteHeight;  // Top of sprite extends upward
	// Clamp to keep sprite below horizon
	if (drawStartY < height / 2)
	{
		int shift = (height / 2) - drawStartY;
		drawStartY += shift;
		drawEndY += shift;
	}
	if (drawStartY < 0) drawStartY = 0;
	if (drawEndY >= height) drawEndY = height - 1;

	int spriteWidth = std::max(1, int(spriteHeight * SPRITE_WIDTH_ASPECT));
	int drawStartX = -spriteWidth / 2 + spriteScreenX;
	if (drawStartX < 0) drawStartX = 0;
	int drawEndX = spriteWidth / 2 + spriteScreenX;
	if (drawEndX >= width) drawEndX = width - 1;

	uint32_t bodyColor = sprite.color;
	uint32_t r = bodyColor & 0xFF;
	uint32_t g = (bodyColor >> 8) & 0xFF;
	uint32_t b = (bodyColor >> 16) & 0xFF;
	uint32_t a = (bodyColor >> 24) & 0xFF;

	uint32_t headColor = ((r * 9 / 10) | ((g * 9 / 10) << 8) | 
						  ((b * 9 / 10) << 16) | (a << 24));
	uint32_t handColor = bodyColor;
	uint32_t wristColor = ((r * 7 / 10) | ((g * 7 / 10) << 8) | 
						   ((b * 7 / 10) << 16) | (a << 24));
	uint32_t legColor = ((r * 6 / 10) | ((g * 6 / 10) << 8) | 
						 ((b * 6 / 10) << 16) | (a << 24));

	bool showLeftArm = (sprite.viewAngle <= 2 || sprite.viewAngle == 7);
	bool showRightArm = (sprite.viewAngle >= 5 || sprite.viewAngle == 0);

	for (int stripe = drawStartX; stripe < drawEndX; stripe++)
	{
		if (stripe >= 0 && stripe < width && transformY < zBuffer[stripe])
		{
			for (int y = drawStartY; y < drawEndY; y++)
			{
				// Calculate texture Y coordinate for bottom-aligned sprite
				// Map screen Y position to texture Y (0.0 = top, 1.0 = bottom)
				double relY = (double)(y - drawStartY) / (double)(drawEndY - drawStartY);
				double relX = (double)(stripe - drawStartX) / (double)spriteWidth;

				bool shouldDraw = false;
				uint32_t color = 0;

				if (relY >= 0.0 && relY < HEAD_MAX_Y)
				{
					if (relX >= 0.30 && relX <= 0.70)
					{
						shouldDraw = true;
						color = headColor;
					}
				}
				else if (relY >= BODY_MIN_Y && relY < BODY_MAX_Y)
				{
					if (relX >= 0.28 && relX <= 0.72)
					{
						shouldDraw = true;
						color = bodyColor;
					}
					
					if (showLeftArm && relX >= 0.08 && relX < 0.28 && relY >= ARM_MIN_Y && relY < ARM_MAX_Y)
					{
						shouldDraw = true;
						color = handColor;
						if (relY >= 0.22 && relY < 0.26)
						{
							color = wristColor;
						}
						if (relY >= 0.48 && ((int)(relX * 30) % 5 < 2))
						{
							color = wristColor;
						}
					}
					if (showRightArm && relX > 0.72 && relX <= 0.92 && relY >= ARM_MIN_Y && relY < ARM_MAX_Y)
					{
						shouldDraw = true;
						color = handColor;
						if (relY >= 0.22 && relY < 0.26)
						{
							color = wristColor;
						}
						if (relY >= 0.48 && ((int)(relX * 30) % 5 < 2))
						{
							color = wristColor;
						}
					}
				}
				else if (relY >= LEG_MIN_Y && relY <= 1.0)
				{
					if (relX >= 0.32 && relX < 0.46)
					{
						shouldDraw = true;
						color = legColor;
					}
					if (relX > 0.54 && relX <= 0.68)
					{
						shouldDraw = true;
						color = legColor;
					}
				}

				if (shouldDraw)
				{
					putPixel(stripe, y, color);
				}
			}
		}
	}
}

void Renderer::drawItemSprites(const Camera& camera, const std::vector<ItemSprite>& items)
{
	for (const ItemSprite& item : items)
	{
		drawItemSprite(item, camera);
	}
}

void Renderer::drawItemSprite(const ItemSprite& item, const Camera& camera)
{
	// Transform item position to camera space
	double spriteX = item.x - camera.getPosX();
	double spriteY = item.y - camera.getPosY();

	double invDet = 1.0 / (camera.getPlaneX() * camera.getDirY() -
						  camera.getDirX() * camera.getPlaneY());

	double transformX = invDet * (camera.getDirY() * spriteX -
									 camera.getDirX() * spriteY);
	double transformY = invDet * (-camera.getPlaneY() * spriteX +
									  camera.getPlaneX() * spriteY);

	if (transformY <= 0.1)
		return;

	int spriteScreenX = int((width / 2) * (1 + transformX / transformY));

	// Size: small cube scaled with distance for depth cue
	double denom = std::pow(std::max(0.1, transformY), SPRITE_DEPTH_EXP);
	int cubeSize = std::max(2, int((height / denom) * 0.04));

	// Anchor at floor like player sprites
	int floorOffset = std::max(SPRITE_FLOOR_OFFSET_PX, int(cubeSize * SPRITE_FLOOR_OFFSET_FRAC));
	int groundLevel = height / 2 + floorOffset;
	int drawEndY = groundLevel;
	int drawStartY = groundLevel - cubeSize;
	if (drawStartY < height / 2)
	{
		int shift = (height / 2) - drawStartY;
		drawStartY += shift;
		drawEndY += shift;
	}
	if (drawStartY < 0) drawStartY = 0;
	if (drawEndY >= height) drawEndY = height - 1;

	int drawStartX = spriteScreenX - cubeSize / 2;
	int drawEndX = spriteScreenX + cubeSize / 2;
	if (drawStartX < 0) drawStartX = 0;
	if (drawEndX >= width) drawEndX = width - 1;

	uint32_t cubeColor = 0x0000FFFF; // Bright blue (assuming RGBA layout)

	for (int x = drawStartX; x < drawEndX; ++x)
	{
		if (transformY < zBuffer[x])
		{
			for (int y = drawStartY; y < drawEndY; ++y)
			{
				putPixel(x, y, cubeColor);
			}
		}
	}
}
