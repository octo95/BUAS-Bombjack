#pragma once
#include "game/entities/Entity.h"

namespace Tmpl8
{
class Player : public Entity
{
public:
    Player();

    // Main methods
    void Init() override;
    void Update(float deltaTime) override;
    void Render(Surface* sfc) override;
    void HandleInput(int key, bool keyPressed);
    void Reset();

    // Getters
    inline bool IsGrounded() const { return isGrounded; }

    // Setters
    inline void SetGrounded(const bool grounded) { isGrounded = grounded; }

    // Overrides
    void UpdateMovement(float const deltaTime) override;
    void UpdateAnimation() override;
    void PlayDieAnimation();

private:
    // Animation
    Sprite* dieAnimation;
    int dieFrame;

    // Helper functions
    void UpdateGliding();
    void UpdateStates();

    // Physics
    bool isGrounded;

    // Input
    enum Keys { KEY_LEFT, KEY_RIGHT, KEY_SPACE, KEY_UP, KEY_COUNT };
    int keys[KEY_COUNT] = { GLFW_KEY_LEFT, GLFW_KEY_RIGHT, GLFW_KEY_SPACE, GLFW_KEY_UP };
    bool keyStates[KEY_COUNT] = { false, false, false, false };
    const int* p_WALK_FRAMES;
    static constexpr int WALK_RIGHT_FRAMES[] = { 1, 2, 3, 4 };
    static constexpr int WALK_LEFT_FRAMES[] = { 5, 6, 7, 8 };

    // Physics constants
    static constexpr float MOVE_SPEED = 300.0f;
    static constexpr float FRICTION = 2000.0f;
    static constexpr float MIN_SPEED = 10.0f;
    static constexpr float JUMP_FORCE = 800.0f;
};
}