#include "precomp.h"
#include "AI_Manager.h"
#include "game/entities/ais/AI_Mummy.h"
#include "game/entities/ais/AI_Bird.h"
#include "game/Util.h"
#include "game/entities/Player.h"

using namespace Tmpl8;

AI_Manager::~AI_Manager()
{
    CleanAllAIs();
}

void AI_Manager::Init(const int2* mummySpawns, const int mummyCount, const int2* birdSpawns, const int birdCount, Player* p)
{
    totalAICount = mummyCount + birdCount;
    activeAICount = 0;
    player = p;

    CleanAllAIs();

    // Add bird first (so it spawns instantly at index 0)
    for (int i = 0; i < birdCount && i < MAX_AIS; i++)
    {
        ais[i].type = AI::Bird;
        ais[i].spawnPos = birdSpawns[i];
        ais[i].entity = nullptr;
        ais[i].isActive = false;
    }

    // Add mummies after the bird
    for (int i = 0; i < mummyCount && (birdCount + i) < MAX_AIS; i++)
    {
        ais[birdCount + i].type = AI::Mummy;
        ais[birdCount + i].spawnPos = mummySpawns[i];
        ais[birdCount + i].entity = nullptr;
        ais[birdCount + i].isActive = false;
    }

    if (totalAICount > 0)
    {
        SpawnAI(0);
        activeAICount = 1;
    }

    spawnTimer.reset();
}

void AI_Manager::SpawnAI(const int index)
{
    if (index >= totalAICount || index >= MAX_AIS) return;

    const float2 spawnPos = TileToLevelPos(ais[index].spawnPos);

    switch (ais[index].type)
    {
    case AI::Mummy:
        ais[index].entity = new AI_Mummy(spawnPos);
        break;
	case AI::Bird:
        ais[index].entity = new AI_Bird(spawnPos);
        break;
    }

    ais[index].entity->Init();
    ais[index].isActive = true;
}

void AI_Manager::SpawnNewAIs()
{
    while (activeAICount < totalAICount)
    {
        AI::Type type = ais[activeAICount].type;

        if (type == AI::Bird)
        {
            SpawnAI(activeAICount);
            activeAICount++;
        }
        else if (type == AI::Mummy)
        {
            if (activeAICount == 1 || spawnTimer.hasElapsed(SPAWN_INTERVAL))
            {
                SpawnAI(activeAICount);
                activeAICount++;
                spawnTimer.reset();
                break;
            }
            else
            {
                break;
            }
        }
    }
}

void AI_Manager::CleanAllAIs()
{
    for (int i = 0; i < MAX_AIS; i++)
    {
        if (ais[i].entity != nullptr)
        {
            delete ais[i].entity;
            ais[i].entity = nullptr;
        }
    }
}

void AI_Manager::Update(const float deltaTime)
{
    SpawnNewAIs();

    if (player->GetState() == DEAD)
    {
        MakeAIsLaugh();
    }
    else
    {
        UpdateActiveAIs(deltaTime);
    }
}

void AI_Manager::UpdateActiveAIs(const float deltaTime) const
{
    for (int i = 0; i < activeAICount; i++)
    {
        if (!ais[i].entity) return;

        if (ais[i].type == AI::Bird)
        {
            AI_Bird* bird = (AI_Bird*)ais[i].entity;
            bird->SetTarget(player->GetPosition());
        }

        ais[i].entity->Update(deltaTime);
    }
}

void AI_Manager::MakeAIsLaugh() const
{
    for (int i = 0; i < activeAICount; i++)
    {
        if (ais[i].entity)
        {
            ais[i].entity->Laugh(0.2f);
        }
    }
}

void AI_Manager::Render(Surface* sfc) const
{
    for (int i = 0; i < totalAICount; i++)
    {
        if (ais[i].entity) ais[i].entity->Render(sfc);
    }
}





