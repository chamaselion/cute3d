#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <cmath>

class Player;

class Camera
{
private:
	double		posX;
	double		posY;
	double		dirX;
	double		dirY;
	double		planeX;
	double		planeY;
	Player*		attachedPlayer;

public:
	Camera();
	Camera(double x, double y, double dirAngle);
	~Camera();

	double		getPosX() const				{ return posX; }
	double		getPosY() const				{ return posY; }
	double		getDirX() const				{ return dirX; }
	double		getDirY() const				{ return dirY; }
	double		getPlaneX() const			{ return planeX; }
	double		getPlaneY() const			{ return planeY; }

	void		setPos(double x, double y)	{ posX = x; posY = y; }
	void		setDir(double dx, double dy);
	void		setPlane(double px, double py) { planeX = px; planeY = py; }

	void		attachToPlayer(Player* player);
	void		detachFromPlayer();
	Player*		getAttachedPlayer() const	{ return attachedPlayer; }

	void		update();
	void		rotate(double angle);
};

#endif
