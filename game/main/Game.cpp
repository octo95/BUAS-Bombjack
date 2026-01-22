// Template, 2024 IGAD Edition
// Get the latest version from: https://github.com/jbikker/tmpl8
// IGAD/NHTV/BUAS/UU - Jacco Bikker - 2006-2024

#include "precomp.h"
#include "game/main/Game.h"
#include "game/debug/Debug.h"
#include "game/managers/BombManager.h"
#include "game/managers/CollisionManager.h"
#include "game/entities/Player.h"
#include "game/map/Level.h"
#include "game/managers/AI_Manager.h"
#include "game/ui/UI.h"

void Game::Init()
{
	tileManager = new TileManager();
	aiManager = new AI_Manager();
	player = new Player();
	ui = new UI();
	bombManager = new BombManager(ui);
	level = new Level(tileManager, bombManager, aiManager, player);
	collisionSystem = new CollisionManager(level);
	ui->Init();
	DEBUG_CALL(Debug::Init(level));
}

void Game::Tick(float deltaTime)
{
	deltaTime /= 1000.0f;
	screen->Clear(0);

	// Updates
	const float2 oldPos = player->GetPosition();
	player->Update(deltaTime);
	if (player->GetState() == GONE)
	{
		level->Reset();
	}
	collisionSystem->UpdatePlayerCollisions(oldPos);
	collisionSystem->UpdateAICollisions();
	level->Update(deltaTime);
	ui->Update(deltaTime);

	// Win condition
	if (bombManager->GetBombCount() == 0) 
	{
		ui->Init();
		level->Next();
	}

	// Renders
	level->Render(screen);
	player->Render(screen);
	ui->Render(screen);
	DEBUG_CALL(Debug::Render(screen));
}

void Game::KeyDown(const int key) 
{ 
	player->HandleInput(key, true);
	DEBUG_CALL(Debug::HandleInput(key));

}

void Game::KeyUp(const int key) 
{ 
	player->HandleInput(key, false);
}

void Game::Shutdown()
{
	delete tileManager;
	delete player;
	delete level;
	delete collisionSystem;
	delete bombManager;
}

