#include "Camera.hpp"
#include "Player.hpp"

Camera::Camera() : posX(0), posY(0), dirX(-1), dirY(0), 
				   planeX(0), planeY(0.66), attachedPlayer(nullptr)
				   {
}

Camera::Camera(double x, double y, double dirAngle) 
	: posX(x), posY(y), attachedPlayer(nullptr)
	{
	dirX = cos(dirAngle);
	dirY = sin(dirAngle);
	planeX = -sin(dirAngle) * 0.66;
	planeY = cos(dirAngle) * 0.66;
}

Camera::~Camera()
{
}

void Camera::setDir(double dx, double dy)
{
	dirX = dx;
	dirY = dy;
	
	planeX = -dy * 0.66;
	planeY = dx * 0.66;
}

void Camera::rotate(double angle)
{
	double oldDirX = dirX;
	dirX = dirX * cos(angle) - dirY * sin(angle);
	dirY = oldDirX * sin(angle) + dirY * cos(angle);

	double oldPlaneX = planeX;
	planeX = planeX * cos(angle) - planeY * sin(angle);
	planeY = oldPlaneX * sin(angle) + planeY * cos(angle);
}

void Camera::attachToPlayer(Player* player)
{
	attachedPlayer = player;
	if (player)
	{
		posX = player->getPosX();
		posY = player->getPosY();
		dirX = player->getDirX();
		dirY = player->getDirY();
		planeX = player->getPlaneX();
		planeY = player->getPlaneY();
	}
}

void Camera::detachFromPlayer()
{
	attachedPlayer = nullptr;
}

void Camera::update()
{
	if (attachedPlayer)
	{
		// ═══════════════════════════════════════════════════════════════════════
		// 📷 CAMERA OFFSET ADJUSTMENT - How to position camera relative to player
		// ═══════════════════════════════════════════════════════════════════════
		
		// Get player's current state
		double playerX = attachedPlayer->getPosX();
		double playerY = attachedPlayer->getPosY();
		double playerDirX = attachedPlayer->getDirX();
		double playerDirY = attachedPlayer->getDirY();
		
		// ───────────────────────────────────────────────────────────────────────
		// CURRENT: Camera is EXACTLY at player position (first-person view)
		// ───────────────────────────────────────────────────────────────────────
		posX = playerX ;
		posY = playerY;
		
		// ───────────────────────────────────────────────────────────────────────
		// OPTION 1: Move camera BACKWARDS (third-person behind player)
		// ───────────────────────────────────────────────────────────────────────
		// Subtract direction vectors to move camera behind the player
		// The number (e.g., 2.0) is the distance in map units
		//
		// posX = playerX - playerDirX * 2.0;  // 2.0 units behind
		// posY = playerY - playerDirY * 2.0;
		
		// ───────────────────────────────────────────────────────────────────────
		// OPTION 2: Move camera to the SIDE (over-the-shoulder view)
		// ───────────────────────────────────────────────────────────────────────
		// Use plane vectors (perpendicular to direction) for side movement
		// Positive values move RIGHT, negative values move LEFT
		//
		// double planeX = attachedPlayer->getPlaneX();
		// double planeY = attachedPlayer->getPlaneY();
		// posX = playerX + planeX * 0.5;  // 0.5 units to the right
		// posY = playerY + planeY * 0.5;
		
		// ───────────────────────────────────────────────────────────────────────
		// OPTION 3: Combine BACKWARDS + SIDE (over-the-shoulder third-person)
		// ───────────────────────────────────────────────────────────────────────
		// double planeX = attachedPlayer->getPlaneX();
		// double planeY = attachedPlayer->getPlaneY();
		// posX = playerX - playerDirX * 1.5 + planeX * 0.4;  // Back 1.5, right 0.4
		// posY = playerY - playerDirY * 1.5 + planeY * 0.4;
		
		// ───────────────────────────────────────────────────────────────────────
		// OPTION 4: Move camera FORWARD (camera in front of player)
		// ───────────────────────────────────────────────────────────────────────
		// Add direction vectors to move camera forward
		//
		// posX = playerX + playerDirX * 1.0;  // 1.0 unit in front
		// posY = playerY + playerDirY * 1.0;
		
		// ═══════════════════════════════════════════════════════════════════════
		
		// Camera always looks in the same direction as the player
		dirX = playerDirX;
		dirY = playerDirY;
		planeX = attachedPlayer->getPlaneX();
		planeY = attachedPlayer->getPlaneY();
	}
}
