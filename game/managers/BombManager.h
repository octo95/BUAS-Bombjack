#pragma once
#include "game/entities/Bomb.h"

namespace Tmpl8
{
    constexpr int MAX_BOMBS = 100;

    class UI;

    class BombManager
    {
    public:
        BombManager(UI* ui);
        ~BombManager();

        void Init(const int tileData[TILEMAP_SIZE][TILEMAP_SIZE]);
        void CollectBomb(int row, int col);
        void SetNextFusingBomb(int i);
        void Render(Surface* target);
        void ClearAllBombs();

        bool HasBombAtPosition(float2 pos) const;
        inline int GetBombCount() const { return Bomb::GetActiveBombs(); }
        inline bool IsBombAtPlayerPos(const float2 tilePos, const int i) const
        {
            const float POS_TOLERANCE = 1.0f;
            const float2 dist = fabs(bombs[i]->GetPosition() - tilePos);
            return dist.x < POS_TOLERANCE && dist.y < POS_TOLERANCE;
        }
        inline void RemoveBomb(const int index)
        {
            if (bombs[index] != nullptr)
            {
                delete bombs[index];
                bombs[index] = nullptr;
            }
        }

    private:
        UI* ui;
        Bomb* bombs[MAX_BOMBS];
        int bombCount;
        int currentFusingIndex;
    };
}