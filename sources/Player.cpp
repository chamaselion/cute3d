#include "Player.hpp"
#include "Map.hpp"
#include "Logger.hpp"

Player::Player()
	: posX(0), posY(0), dirX(-1), dirY(0),
	  planeX(0), planeY(0.66f),
	  moveSpeed(3.0f), rotSpeed(2.0f),
	  name("Player"), bodyColor(128, 128, 128),
	  isLocalPlayer(true), playerId(0)
	  {
}

Player::Player(float x, float y, float dirAngle)
	: posX(x + 0.5f), posY(y + 0.5f),
	  moveSpeed(3.0f), rotSpeed(2.0f),
	  name("Player"), bodyColor(128, 128, 128),
	  isLocalPlayer(true), playerId(0)
	  {
	setDirection(dirAngle);
}

Player::Player(float x, float y, float dirAngle, const std::string& playerName, uint8_t r, uint8_t g, uint8_t b)
	: posX(x + 0.5f), posY(y + 0.5f),
	  moveSpeed(3.0f), rotSpeed(2.0f),
	  name(playerName), bodyColor(r, g, b),
	  isLocalPlayer(false), playerId(0)
	  {
	setDirection(dirAngle);
}

Player::~Player()
{
}

void Player::setPosition(float x, float y)
{
	posX = x;
	posY = y;
}

void Player::setDirection(float angle)
{
	dirX = cos(angle);
	dirY = sin(angle);

	planeX = -dirY * 0.66f;
	planeY = dirX * 0.66f;
}

void Player::setBodyColor(uint8_t r, uint8_t g, uint8_t b)
{
	bodyColor.r = r;
	bodyColor.g = g;
	bodyColor.b = b;
	bodyColor.rgba = (r << 24) | (g << 16) | (b << 8) | 0xFF;
}

bool Player::canMoveTo(const Map& map, float newX, float newY) const {
	return map.isValidPosition(newX, newY);
}

void Player::moveForward(const Map& map, float deltaTime)
{
	float moveAmount = moveSpeed * deltaTime;
	float newX = posX + dirX * moveAmount;
	float newY = posY + dirY * moveAmount;
	
	if (canMoveTo(map, newX, posY))
		posX = newX;
	if (canMoveTo(map, posX, newY))
		posY = newY;
}

void Player::moveBackward(const Map& map, float deltaTime)
{
	float moveAmount = moveSpeed * deltaTime;
	float newX = posX - dirX * moveAmount;
	float newY = posY - dirY * moveAmount;
	
	if (canMoveTo(map, newX, posY))
		posX = newX;
	if (canMoveTo(map, posX, newY))
		posY = newY;
}

void Player::strafeLeft(const Map& map, float deltaTime)
{
	float moveAmount = moveSpeed * deltaTime;
	float newX = posX - planeX * moveAmount * 1.5f;
	float newY = posY - planeY * moveAmount * 1.5f;
	
	if (canMoveTo(map, newX, posY))
		posX = newX;
	if (canMoveTo(map, posX, newY))
		posY = newY;
}

void Player::strafeRight(const Map& map, float deltaTime)
{
	float moveAmount = moveSpeed * deltaTime;
	float newX = posX + planeX * moveAmount * 1.5f;
	float newY = posY + planeY * moveAmount * 1.5f;
	
	if (canMoveTo(map, newX, posY))
		posX = newX;
	if (canMoveTo(map, posX, newY))
		posY = newY;
}

void Player::rotateLeft(float deltaTime)
{
	float rotAmount = -rotSpeed * deltaTime;  // Negative for left rotation
	
	// Rotate direction vector
	float oldDirX = dirX;
	dirX = dirX * cos(rotAmount) - dirY * sin(rotAmount);
	dirY = oldDirX * sin(rotAmount) + dirY * cos(rotAmount);
	
	// Rotate camera plane
	float oldPlaneX = planeX;
	planeX = planeX * cos(rotAmount) - planeY * sin(rotAmount);
	planeY = oldPlaneX * sin(rotAmount) + planeY * cos(rotAmount);
}

void Player::rotateRight(float deltaTime)
{
	float rotAmount = rotSpeed * deltaTime;  // Positive for right rotation
	
	// Rotate direction vector
	float oldDirX = dirX;
	dirX = dirX * cos(rotAmount) - dirY * sin(rotAmount);
	dirY = oldDirX * sin(rotAmount) + dirY * cos(rotAmount);
	
	// Rotate camera plane
	float oldPlaneX = planeX;
	planeX = planeX * cos(rotAmount) - planeY * sin(rotAmount);
	planeY = oldPlaneX * sin(rotAmount) + planeY * cos(rotAmount);
}
