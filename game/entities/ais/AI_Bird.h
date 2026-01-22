// AI_Bird.h
#pragma once
#include "game/entities/Entity.h"

namespace Tmpl8
{
    class AI_Bird : public Entity
    {
    public:
        AI_Bird(float2 position);
        void Init();
        void Update(const float deltaTime);

        // Setters
        inline void SetTarget(const float2& pos) { targetPos = pos; }
        inline void SetTouchedWall(const bool touched) { touchedWall = touched; }

        // Overrides
        void OnEnterState(EntityState newState) override;
        void UpdateMovement(const float deltaTime) override;
        void DecideNextMove();
        void ExecuteMove(float deltaTime);
        float2 GetDirectionVector() const;
        void PushBackFromWall();
        void ResetToIdle();
        void UpdateAnimation() override;
        void Laugh(const float laughingSpeed) override;

private:
    Timer moveTimer;
    bool touchedWall;
    float2 targetPos;
    static constexpr float PUSH_BACK_DISTANCE = 2.0f;
    static constexpr float TARGET_DURATION = 0.25f;
    static constexpr float MOVE_DURATION = 1.0f;
    static constexpr float FLY_SPEED = 100.0f;

    // Animation
    static constexpr int RIGHT_FRAMES[] = { 4, 5, 6, 7 };
    static constexpr int LEFT_FRAMES[] = { 0, 1, 2, 3 };
    static constexpr int IDLE_FRAMES[] = { 8, 9, 10 };
    };
}