#pragma once

namespace Tmpl8
{
    class Player;
    class TileManager;
    class BombManager;
    class AI_Manager;
    class AI_Bird;
    class AI_Mummy;
    class Level;

    struct EntityCollisionInfo
    {
        int skeletonIndex;
        bool touched;
    };

    struct CollisionInfo
    {
        bool left;
        bool right;
        bool top;
        bool bottom;
        bool grounded;
    };

    class CollisionManager
    {
    public:
        CollisionManager(Level* l);

        void UpdatePlayerCollisions(float2 oldPos) const;
        void UpdateAICollisions() const;
        void ApplyBirdCollisionLogic(AI_Bird* bird) const;
        void ApplyMummyCollisionLogic(AI_Mummy* mummy) const;

    private:
        Player* player;
        TileManager* tileManager;
        BombManager* bombManager;
        AI_Manager* aiManager;
        Level* level;

        void CheckBombCollision(float2 playerPos) const;
        bool CheckTilesAroundBomb(int row, int col, int& outBombRow, int& outBombCol) const;
        CollisionInfo GetCollisionInfo(float2 pos, float2 hitboxOffset, float2 hitboxSize) const;
    };
}
