#pragma once
#include "game/entities/Entity.h"

namespace Tmpl8
{
    class AI_Mummy;
    class Player;

    struct AI
    {
        enum Type { Mummy, Bird };

        Type type;
        Entity* entity = nullptr;
        int2 spawnPos;
        bool isActive = false;
    };

    class AI_Manager
    {
    public:
        ~AI_Manager();
        void CleanAllAIs();
        void Init(const int2* mummySpawns, const int mummyCount, const int2* birdSpawns, const int birdCount, Player* p);
        void Update(float deltaTime);
        void SpawnNewAIs();
        void MakeAIsLaugh() const;
        void UpdateActiveAIs(float deltaTime) const;
        void Render(Surface* sfc) const;

        inline int GetTotalAICount() const { return totalAICount; }
        inline Entity* GetAI(const int index) const { return ais[index].entity; }
        inline AI::Type GetAIType(const int index) const { return ais[index].type; }
        inline int GetActiveAICount() const { return activeAICount; }
    private:
        void SpawnAI(int index);

        AI ais[MAX_AIS] = {};
        Player* player;
        Timer spawnTimer; 

        int totalAICount = 0;
        int activeAICount = 0;
        static constexpr float SPAWN_INTERVAL = 3.0f;
    };
}

