#include "precomp.h"
#include "game/entities/ais/AI_Mummy.h"

using namespace Tmpl8;

AI_Mummy::AI_Mummy(float2 const position)
{
    // Load assets only
    sprite = new Sprite(new Surface("assets/objects/img_ai_mummy.png"), 8);
    hitboxSize = sprite->GetSize() * 0.8f;
    animationDuration = 0.1f;
    speed = 120.0f;

    // Store spawn position for Init
    spawnPos = position - float2(0.0f, FALLING_SPAWN_OFFSET);
}

void AI_Mummy::Init()
{
    Entity::Init();  // Reset base class state

    // Reset mummy-specific state
    pos = spawnPos;
    direction = RIGHT;
    state = APPEAR;
    ignoringEdge = false;
}

void AI_Mummy::Update(const float deltaTime)
{
    if (state == APPEAR) return;
    UpdateMovement(deltaTime);
    UpdateAnimation();
}

void AI_Mummy::OnEnterState(const EntityState newState)
{
    if (newState == INITIALIZE)
    {
        SetState(FALL);
        return;
    }

    if (newState == FALL)
        ignoringEdge = false;

    if (newState == TURN)
    {
        currentFrame = 0;
        direction = (direction == LEFT) ? RIGHT : LEFT;
    }
}

void AI_Mummy::OnLeaveState(const EntityState oldState, const EntityState newState)
{
    if (oldState == TURN && newState != TURN)
    {
        if (direction == LEFT)  
            pos.x -= 0.5f;
        else if (direction == RIGHT) 
            pos.x += 0.5f;
    }

    if (oldState == FALL && newState != FALL)
        vel.y = 0;
}

void AI_Mummy::UpdateMovement(const float deltaTime)
{
    if (state == MOVE)
    {
        if (direction == LEFT)
            pos.x -= deltaTime * speed;
        else if (direction == RIGHT)
            pos.x += deltaTime * speed;
    }
    else if (state == FALL)
        UpdateGravity(deltaTime);
}

void AI_Mummy::UpdateAnimation()
{
    switch (state)
    {
    case APPEAR:
        currentFrame = 0;
        break;
    case FALL:
        CycleFrames(FALL_FRAMES, 2);
        break;
    case MOVE:
    {
        CycleFrames((direction == LEFT) ? WALK_LEFT_FRAMES : WALK_RIGHT_FRAMES, 4);
        break;
    }
    case TURN:
        currentFrame = 0;
        if (timer.hasElapsed(animationDuration * 0.75f))
            SetState(MOVE);
        break;
    }
}

void AI_Mummy::Laugh(const float laughingSpeed)
{
    currentFrame = 0;
    static Timer laughTimer;
    static int laughFrame = 0;

    if (laughTimer.hasElapsed(laughingSpeed))
    {
        laughFrame = (laughFrame == 0) ? 1 : 0;  
        laughTimer.reset();
    }

    currentFrame = laughFrame;
}
