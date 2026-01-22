#pragma once
#include "game/entities/Entity.h"

namespace Tmpl8
{
    enum BombState {BOMB_IDLE, BOMB_FUSING, BOMB_COLLECTED, BOMB_GONE};

    class Bomb : public Entity
    {
    public:
        Bomb(float2 position);
        ~Bomb() override;

        void Render(Surface* target) override;
        void UpdateAnimation(BombState newState);

        // Getters
        BombState GetState() const { return state; }
        static int GetActiveBombs() { return activeBombs; }

        // Setters
        void SetState(const BombState newState) { state = newState; }

        // Static declaration
        static int activeBombs;
    private:
        BombState state;

        // Animation
        static constexpr int FUSING_FRAMES[] = { 0, 1 };
    };
}