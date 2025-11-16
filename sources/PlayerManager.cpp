#include "PlayerManager.hpp"
#include "Logger.hpp"

PlayerManager::PlayerManager() : nextPlayerId(1), localPlayer(nullptr)
{
	LOG_DEBUG("PlayerManager created");
}

PlayerManager::~PlayerManager()
{
	clear();
	LOG_DEBUG("PlayerManager destroyed");
}

Player* PlayerManager::addPlayer(float x, float y, float dirAngle, const std::string& name,
								  uint8_t r, uint8_t g, uint8_t b)
{
	Player* player = new Player(x, y, dirAngle, name, r, g, b);
	player->setPlayerId(nextPlayerId++);
	
	players.push_back(std::unique_ptr<Player>(player));
	
	LOG_INFO("Player added: " + name + " (ID: " + std::to_string(player->getPlayerId()) + 
			 ") Color: RGB(" + std::to_string(r) + "," + std::to_string(g) + "," + std::to_string(b) + ")");
	
	return player;
}

void PlayerManager::removePlayer(int playerId)
{
	for (auto it = players.begin(); it != players.end(); ++it)
	{
		if ((*it)->getPlayerId() == playerId)
		{
			LOG_INFO("Player removed: " + (*it)->getName() + " (ID: " + std::to_string(playerId) + ")");
			players.erase(it);
			return;
		}
	}
	LOG_WARNING("Attempted to remove non-existent player ID: " + std::to_string(playerId));
}

Player* PlayerManager::getPlayer(int playerId)
{
	for (auto& player : players)
	{
		if (player->getPlayerId() == playerId)
		{
			return player.get();
		}
	}
	return nullptr;
}

Player* PlayerManager::getPlayerByName(const std::string& name)
{
	for (auto& player : players)
	{
		if (player->getName() == name)
		{
			return player.get();
		}
	}
	return nullptr;
}

Player* PlayerManager::getPlayerAt(size_t index)
{
	if (index >= players.size())
		return nullptr;
	return players[index].get();
}

std::vector<Player*> PlayerManager::
getAllPlayers()
{
	std::vector<Player*> result;
	result.reserve(players.size());
	for (auto& player : players)
	{
		result.push_back(player.get());
	}
	return result;
}

void PlayerManager::updateAll(float deltaTime)
{
	(void)deltaTime;
}

void PlayerManager::clear()
{
	players.clear();
	localPlayer = nullptr;
	LOG_INFO("PlayerManager cleared all players");
}
