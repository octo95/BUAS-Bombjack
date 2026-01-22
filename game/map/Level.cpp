#include "precomp.h"
#include "game/map/Level.h"
#include "game/Util.h"
#include "game/managers/TileManager.h"
#include "game/managers/BombManager.h"
#include "game/managers/AI_Manager.h"
#include "game/entities/Player.h"
#include "game/ui/UI.h"

using namespace Tmpl8;

Level::Level(TileManager* tm, BombManager* bm, AI_Manager* am, Player* p) : 
	tileManager(tm),
	bombManager(bm),
	aiManager(am),
	player(p)
{
	// Load backgrounds
	for (int i = 0; i < 5; i++)
	{
		char filename[64];
		sprintf(filename, "assets/map/img_bg_map%d.png", i);
		background[i] = CreateScaledSurface(filename);
	}

	// Initialize map surfaces
	for (unsigned int i = 0; i < 5; i++) 
	{
		map[i] = nullptr;
	}

	// Initialize the first level by default
	Init(0);
}

Level::~Level()
{
	for (unsigned int i = 0; i < 5; i++)
	{
		delete map[i];
		delete background[i];
	}

}

void Level::Init(const int level)
{
	srand(static_cast<unsigned int>(time(nullptr)));

	levelIndex = level;
	player->Init();

	const LevelData& currentLevel = levels[level];

	tileManager->Init(currentLevel.tilemap, currentLevel.tileColor);
	bombManager->Init(currentLevel.tilemap);

	aiManager->Init(currentLevel.mummySpawns, currentLevel.mummyCount, currentLevel.birdSpawns, currentLevel.birdCount, player);
}

void Level::Update(const float deltaTime) const
{
	aiManager->Update(deltaTime);
}

void Level::Render(Surface* sfc) const
{
	RenderBackground(sfc);
	tileManager->Render(sfc);
	bombManager->Render(sfc);
	aiManager->Render(sfc);
}

void Level::RenderBackground(Surface* sfc) const
{
	const float2 sfcCenter = float2((float)sfc->width - (float)background[0]->width, (float)sfc->height - (float)background[0]->height) / 2.0f;
	background[levelIndex]->CopyTo(sfc, (int)sfcCenter.x, (int)sfcCenter.y);
}
