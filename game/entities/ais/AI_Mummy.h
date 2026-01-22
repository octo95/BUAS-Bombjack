#pragma once
#include "game/entities/Entity.h"

namespace Tmpl8
{
    class AI_Mummy : public Entity
    {
    public:
        AI_Mummy(float2 const position);
        void Init() override;
        void Update(float const deltaTime);

        // Getters
        inline void SetIgnoringEdge(const bool value) { ignoringEdge = value; }
        inline bool IsIgnoringEdge() const { return ignoringEdge; }

        // Overrides
        void OnLeaveState(EntityState oldState, EntityState newState) override;
        void OnEnterState(EntityState newState) override;
        void UpdateMovement(float const deltaTime) override;
        void UpdateAnimation() override;
        void Laugh(const float laughingSpeed) override;

    private:
        // Movement
        bool ignoringEdge;
        static constexpr float WALK_SPEED = 120.0f;
        static constexpr float FALLING_SPAWN_OFFSET = 20.0f;

        // Animation
        static constexpr int FALL_FRAMES[] = { 0, 1 };
        static constexpr int WALK_LEFT_FRAMES[] = { 5, 6, 5, 7 };
        static constexpr int WALK_RIGHT_FRAMES[] = { 2, 3, 2, 4 };
    };
}