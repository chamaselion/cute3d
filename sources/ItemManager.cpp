#include "ItemManager.hpp"
#include "Player.hpp"
#include "Logger.hpp"

ItemManager::ItemManager() : collectionRange(0.5f)
{
	LOG_DEBUG("ItemManager created");
}

ItemManager::~ItemManager()
{
	clear();
	LOG_DEBUG("ItemManager destroyed");
}

void ItemManager::addItem(Item* item)
{
	if (!item)
	{
		LOG_WARNING("Attempted to add null item to ItemManager");
		return;
	}

	items.push_back(std::unique_ptr<Item>(item));
	LOG_INFO("Item added to manager: " + item->getName());
}

void ItemManager::update(float deltaTime)
{
	for (auto& item : items)
	{
		if (item && item->getIsActive())
		{
			item->update(deltaTime);
		}
	}
}

void ItemManager::checkCollisions(Player& player)
{
	float playerX = player.getPosX();
	float playerY = player.getPosY();

	for (auto& item : items)
	{
		if (!item || !item->getIsActive() || item->getIsCollected())
			continue;

		if (item->isInRange(playerX, playerY, collectionRange))
		{
			std::cout << "*** COLLECTED: " << item->getName() 
					  << " (Value: " << item->getValue() << ") ***" << std::endl;
			LOG_INFO("Player collected item: " + item->getName());
			item->onCollect();
		}
	}
}

void ItemManager::render(float playerX, float playerY, float playerDirX, float playerDirY) const {
	for (const auto& item : items)
	{
		if (item && item->getIsActive() && !item->getIsCollected())
			item->render(playerX, playerY, playerDirX, playerDirY);
	}
}

void ItemManager::clear()
{
	items.clear();
	LOG_INFO("ItemManager cleared all items");
}

size_t ItemManager::getActiveItemCount() const {
	size_t count = 0;
	for (const auto& item : items)
	{
		if (item && item->getIsActive() && !item->getIsCollected())
		{
			count++;
		}
	}
	return count;
}

Item* ItemManager::getItemAt(size_t index) const {
	if (index >= items.size())
		return nullptr;
	return items[index].get();
}

std::vector<Item*> ItemManager::getActiveItems() const {
	std::vector<Item*> out;
	out.reserve(items.size());
	for (const auto& item : items)
	{
		if (item && item->getIsActive() && !item->getIsCollected())
			out.push_back(item.get());
	}
	return out;
}
