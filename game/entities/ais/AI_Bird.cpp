#include "precomp.h"
#include "game/entities/ais/AI_Bird.h"

using namespace Tmpl8;

AI_Bird::AI_Bird(float2 const position)
{

    sprite = new Sprite(new Surface("assets/objects/img_ai_bird.png"), 11);
    hitboxSize = sprite->GetSize() * 0.8f;
    animationDuration = 0.1f;
    speed = 120.0f;
    spawnPos = position;
}

void AI_Bird::Init()
{
    Entity::Init(); 
    pos = spawnPos;
    targetPos = spawnPos;
    direction = RIGHT;
    state = APPEAR;
    touchedWall = false;
}
void AI_Bird::Update(const float deltaTime)
{
    if (state == APPEAR) return;
    UpdateMovement(deltaTime);
    UpdateAnimation();
}

void AI_Bird::OnEnterState(const EntityState newState)
{
    if (newState == INITIALIZE)
        SetState(IDLE);

    if (newState == MOVE)
        touchedWall = false;  
}

void AI_Bird::UpdateMovement(const float deltaTime)
{
    if (state == IDLE && moveTimer.hasElapsed(TARGET_DURATION))
        DecideNextMove();

    if (state == MOVE)
        ExecuteMove(deltaTime);
}

void AI_Bird::DecideNextMove()
{
    const float2 dpos = targetPos - pos;

    // Determine which axis to move on
    bool moveInX = (abs(dpos.x) > abs(dpos.y));

    // If we hit a wall last time, try the other axis
    if (touchedWall)
        moveInX = !moveInX;

    // Set direction
    if (moveInX)
    {
        if (dpos.x > 0)      direction = RIGHT;
        else if (dpos.x < 0) direction = LEFT;
        else                 return;
    }
    else
    {
        if (dpos.y > 0)      direction = DOWN;
        else if (dpos.y < 0) direction = UP;
        else                 return;
    }

    touchedWall = false; 
    SetState(MOVE);
}

void AI_Bird::ExecuteMove(const float deltaTime)
{
    // If Bird gets stuck during the move, push back
    PushBackFromWall();

    // Update movement
    pos += GetDirectionVector() * speed * deltaTime;

    // Move finished
    if (moveTimer.hasElapsed(MOVE_DURATION))
        ResetToIdle();
}

float2 AI_Bird::GetDirectionVector() const
{
    switch (direction)
    {
    case RIGHT: return { 1.0f, 0.0f };
    case LEFT:  return { -1.0f, 0.0f };
    case DOWN:  return { 0.0f, 1.0f };
    case UP:    return { 0.0f, -1.0f };
    default:    return { 0.0f, 0.0f };
    }
}

void AI_Bird::PushBackFromWall()
{
    if (touchedWall)
    {
        pos -= GetDirectionVector() * PUSH_BACK_DISTANCE;
        ResetToIdle();
    }
}

void AI_Bird::ResetToIdle()
{
    SetState(IDLE);
    moveTimer.reset();
}

void AI_Bird::UpdateAnimation()
{
    switch (direction)
    {
    case RIGHT: CycleFrames(RIGHT_FRAMES, 4); break;
    case LEFT:  CycleFrames(LEFT_FRAMES, 4); break;
    default:    CycleFrames(IDLE_FRAMES, 3); break;
    }
}

void AI_Bird::Laugh(const float laughingSpeed)
{
    const int* frames;
    static Timer laughTimer;

    if (direction == RIGHT)         frames = RIGHT_FRAMES;
    else if (direction == LEFT)     frames = LEFT_FRAMES;
    else                            frames = IDLE_FRAMES;

    const int frameCount = (direction == RIGHT || direction == LEFT) ? 4 : 3;

    if (laughTimer.hasElapsed(laughingSpeed / 5.0f))
    {
        animationStep = (animationStep + 1) % frameCount;
        laughTimer.reset();
    }

    currentFrame = frames[animationStep];
}