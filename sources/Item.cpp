#include "Item.hpp"
#include "Logger.hpp"
#include "TextureManager.hpp"

Item::Item(float x, float y, ItemType itemType, const std::string& itemName)
	: posX(x), posY(y), type(itemType), name(itemName),
	  texture(nullptr), isCollected(false), isActive(true), value(0)
	  {
	LOG_DEBUG("Item created: " + itemName + " at (" + std::to_string(x) + ", " + std::to_string(y) + ")");
}

Item::~Item()
{
	LOG_DEBUG("Item destroyed: " + name);
}

void Item::update(float deltaTime)
{
	(void)deltaTime;
	if (!isActive || isCollected)
		return;
}

void Item::render(float playerX, float playerY, float playerDirX, float playerDirY) const {
	(void)playerX;
	(void)playerY;
	(void)playerDirX;
	(void)playerDirY;
	if (!isActive || isCollected || !texture)
		return;
}

bool Item::isInRange(float x, float y, float range) const {
	if (!isActive || isCollected)
		return false;

	float dx = posX - x;
	float dy = posY - y;
	float distance = std::sqrt(dx * dx + dy * dy);

	return distance <= range;
}

HealthPack::HealthPack(float x, float y, int amount)
	: Item(x, y, ItemType::HEALTH_PACK, "Health Pack"), healAmount(amount)
	{
	value = amount;
	LOG_INFO("HealthPack created at (" + std::to_string(x) + ", " + std::to_string(y) + ") healing " + std::to_string(amount));
}

HealthPack::~HealthPack()
{
}

void HealthPack::onCollect()
{
	LOG_INFO("HealthPack collected! Healing: " + std::to_string(healAmount));
	collect();
}

KeyItem::KeyItem(float x, float y, int id, const std::string& tag)
	: Item(x, y, ItemType::KEY, "Key"), keyId(id), doorTag(tag)
	{
	value = id;
	LOG_INFO("Key created at (" + std::to_string(x) + ", " + std::to_string(y) + ") for door: " + tag);
}

KeyItem::~KeyItem()
{
}

void KeyItem::onCollect()
{
	LOG_INFO("Key collected! ID: " + std::to_string(keyId) + " for door: " + doorTag);
	collect();
}

TreasureItem::TreasureItem(float x, float y, int pointValue)
	: Item(x, y, ItemType::TREASURE, "Treasure"), points(pointValue)
	{
	value = pointValue;
	LOG_INFO("Treasure created at (" + std::to_string(x) + ", " + std::to_string(y) + ") worth " + std::to_string(pointValue) + " points");
}

TreasureItem::~TreasureItem()
{
}

void TreasureItem::onCollect()
{
	LOG_INFO("Treasure collected! Points: " + std::to_string(points));
	collect();
}
