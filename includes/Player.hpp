#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <cmath>
#include <string>
#include <cstdint>

class Map;

struct PlayerColor
{
	uint8_t		r;
	uint8_t		g;
	uint8_t		b;
	uint32_t	rgba;

	PlayerColor(uint8_t red, uint8_t green, uint8_t blue)
		: r(red), g(green), b(blue), rgba((red << 24) | (green << 16) | (blue << 8) | 0xFF) {}
};

class Player
{
private:
	float				posX;
	float				posY;
	float				dirX;
	float				dirY;
	float				planeX;
	float				planeY;
	float				moveSpeed;
	float				rotSpeed;
	std::string			name;
	PlayerColor			bodyColor;
	bool				isLocalPlayer;
	int					playerId;

public:
	Player();
	Player(float x, float y, float dirAngle);
	Player(float x, float y, float dirAngle, const std::string& playerName, uint8_t r, uint8_t g, uint8_t b);
	~Player();

	// Movement speed/rotation adjustable via setMovementSpeed / setRotationSpeed
	void moveForward(const Map& map, float deltaTime);
	void moveBackward(const Map& map, float deltaTime);
	void strafeLeft(const Map& map, float deltaTime);
	void strafeRight(const Map& map, float deltaTime);
	void rotateLeft(float deltaTime);
	void rotateRight(float deltaTime);

	float				getPosX() const					{ return posX; }
	float				getPosY() const					{ return posY; }
	float				getDirX() const					{ return dirX; }
	float				getDirY() const					{ return dirY; }
	float				getPlaneX() const				{ return planeX; }
	float				getPlaneY() const				{ return planeY; }
	std::string			getName() const					{ return name; }
	PlayerColor			getBodyColor() const			{ return bodyColor; }
	bool				getIsLocalPlayer() const		{ return isLocalPlayer; }
	int					getPlayerId() const				{ return playerId; }
	uint32_t			getColorRGBA() const			{ return bodyColor.rgba; }

	void				setPosition(float x, float y);
	void				setDirection(float angle);
	void				setMovementSpeed(float speed)	{ moveSpeed = speed; }
	void				setRotationSpeed(float speed)	{ rotSpeed = speed; }
	void				setName(const std::string& n)	{ name = n; }
	void				setBodyColor(uint8_t r, uint8_t g, uint8_t b);
	void				setIsLocalPlayer(bool local)	{ isLocalPlayer = local; }
	void				setPlayerId(int id)				{ playerId = id; }

private:
	bool				canMoveTo(const Map& map, float newX, float newY) const;
};

#endif
