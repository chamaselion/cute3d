#ifndef ITEM_HPP
#define ITEM_HPP

#include <string>
#include <SDL2/SDL.h>
#include <cmath>

struct Texture;

enum class ItemType
{
	HEALTH_PACK,
	AMMO,
	KEY,
	TREASURE,
	WEAPON,
	ARMOR
};

class Item
{
protected:
	float			posX;
	float			posY;
	ItemType		type;
	std::string		name;
	Texture*		texture;
	bool			isCollected;
	bool			isActive;
	int				value;

public:
	Item(float x, float y, ItemType itemType, const std::string& itemName);
	virtual ~Item();

	virtual void	update(float deltaTime);
	virtual void	onCollect() = 0;
	virtual void	render(float playerX, float playerY, float playerDirX, float playerDirY) const;

	float			getPosX() const					{ return posX; }
	float			getPosY() const					{ return posY; }
	ItemType		getType() const					{ return type; }
	std::string		getName() const					{ return name; }
	bool			getIsCollected() const			{ return isCollected; }
	bool			getIsActive() const				{ return isActive; }
	int				getValue() const				{ return value; }

	void			setTexture(Texture* tex)		{ texture = tex; }
	void			setActive(bool active)			{ isActive = active; }
	void			collect()						{ isCollected = true; isActive = false; }

	bool			isInRange(float x, float y, float range) const;
};

class HealthPack : public Item
{
private:
	int				healAmount;

public:
	HealthPack(float x, float y, int amount);
	~HealthPack();

	void			onCollect() override;
	int				getHealAmount() const			{ return healAmount; }
};

class KeyItem : public Item
{
private:
	int				keyId;
	std::string		doorTag;

public:
	KeyItem(float x, float y, int id, const std::string& tag);
	~KeyItem();

	void			onCollect() override;
	int				getKeyId() const				{ return keyId; }
	std::string		getDoorTag() const				{ return doorTag; }
};

class TreasureItem : public Item
{
private:
	int				points;

public:
	TreasureItem(float x, float y, int pointValue);
	~TreasureItem();

	void			onCollect() override;
	int				getPoints() const				{ return points; }
};

#endif
