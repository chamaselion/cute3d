#ifndef PLAYER_MANAGER_HPP
#define PLAYER_MANAGER_HPP

#include "Player.hpp"
#include <vector>
#include <memory>
#include <string>
#include <cstdint>
#include <iostream>

class PlayerManager
{
private:
	std::vector<std::unique_ptr<Player>>	players;
	int										nextPlayerId;
	Player*									localPlayer;

public:
	PlayerManager();
	~PlayerManager();

	Player*			addPlayer(float x, float y, float dirAngle, const std::string& name,
						uint8_t r, uint8_t g, uint8_t b);
	void			removePlayer(int playerId);
	Player*			getPlayer(int playerId);
	Player*			getPlayerByName(const std::string& name);
	Player*			getLocalPlayer()					{ return localPlayer; }
	
	void					setLocalPlayer(Player* player)		{ localPlayer = player; }
	size_t					getPlayerCount() const				{ return players.size(); }
	Player*					getPlayerAt(size_t index);
	std::vector<Player*>	getAllPlayers();
	
	void			updateAll(float deltaTime);
	void			clear();
};

#endif
