// Template, 2024 IGAD Edition
// Get the latest version from: https://github.com/jbikker/tmpl8
// IGAD/NHTV/BUAS/UU - Jacco Bikker - 2006-2024

#pragma once
//#include "world.h"
#include "game/debug/Debug.h"
#include "game/managers/BombManager.h"
#include "game/managers/TileManager.h"
#include "game/entities/Player.h"
#include "game/managers/CollisionManager.h"
#include "game/map/Level.h"
#include "game/ui/UI.h"

namespace Tmpl8
{

class Game : public TheApp
{
public:
	// game flow methods
	void Init();
	void Tick( float deltaTime );
	void Shutdown();

	// input handling
	void KeyUp(int key); 
	void KeyDown(int key);

	// data members
	TileManager* tileManager;
	AI_Manager* aiManager;
	Player* player;
	Level* level;
	CollisionManager* collisionSystem;
	BombManager* bombManager;
	UI* ui;
};

} // namespace Tmpl8