#ifndef ITEM_MANAGER_HPP
#define ITEM_MANAGER_HPP

#include "Item.hpp"
#include <vector>
#include <memory>
#include <iostream>

class Player;
class Map;

class ItemManager
{
private:
	std::vector<std::unique_ptr<Item>>	items;
	float								collectionRange;

public:
	ItemManager();
	~ItemManager();

	void			addItem(Item* item);
	void			update(float deltaTime);
	void			checkCollisions(Player& player);
	void			render(float playerX, float playerY, float playerDirX, float playerDirY) const;
	void			clear();

	size_t			getItemCount() const						{ return items.size(); }
	size_t			getActiveItemCount() const;
	Item*			getItemAt(size_t index) const;
	std::vector<Item*>			getActiveItems() const;

	void			setCollectionRange(float range)			{ collectionRange = range; }
	float			getCollectionRange() const					{ return collectionRange; }
};

#endif
