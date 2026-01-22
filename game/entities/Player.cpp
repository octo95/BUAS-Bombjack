#include "precomp.h"
#include "game/entities/player.h"
#include "game/Util.h"

using namespace Tmpl8;

Player::Player() : p_WALK_FRAMES(nullptr)
{
    // Load player-specific assets
    sprite = new Sprite(new Surface("assets/player/img_bombjack.png"), 24);
    dieAnimation = new Sprite(new Surface("assets/player/img_bombjack_die.png"), 7);
    hitboxSize = sprite->GetSize() * 0.8f;
    animationDuration = 0.08f;
}

void Player::Init()
{
    Entity::Init();  
    state = IDLE;
    dieFrame = 0;
    pos = float2(SCRWIDTH, SCRHEIGHT) / 2.0f;
    isGrounded = false;
}

void Player::Update(const float deltaTime)
{
	Entity::Update(deltaTime);
    UpdateStates();
}

void Player::Render(Surface* sfc)
{
    if (state == DEAD)
    {
        const float2 diePos = pos + float2(-3.0f, -8.0f) * UPSCALE;  // Offset the dying animation to the player
        dieAnimation->SetFrame(currentFrame);
        dieAnimation->DrawScaled(diePos, dieAnimation->GetSize() * UPSCALE, sfc);
    }
    else
    {
		Entity::Render(sfc);
    }
}

void Player::UpdateStates()
{
    if (state == DEAD || state == GONE) return;

    const bool walking = keyStates[KEY_LEFT] || keyStates[KEY_RIGHT];
    const bool jumping = vel.y < 0;

    if (isGrounded)
    {
        if (walking)    state = MOVE;
        else            state = IDLE;
    }
    else
    {
        if (jumping)    state = JUMP;
        else            state = FALL;
    }

    UpdateGliding();
}

void Player::UpdateMovement(float const deltaTime)
{
    if (state == DEAD || state == GONE) return;
    // Left movement
    if (keyStates[KEY_LEFT])        vel.x = -MOVE_SPEED;

    // Right movement
    else if (keyStates[KEY_RIGHT])  vel.x = MOVE_SPEED;

    // Slide after horizontal movement
    else
    {
        if (vel.x > 0)
        {
            vel.x -= FRICTION * deltaTime;
            if (vel.x < MIN_SPEED)  vel.x = 0;
        }
        else if (vel.x < 0)
        {
            vel.x += FRICTION * deltaTime;
            if (-vel.x < MIN_SPEED) vel.x = 0;
        }
    }

    // Update horizontal pos
    pos.x += vel.x * deltaTime;

    // Jump
    if (keyStates[KEY_SPACE] && isGrounded)
    {
        if (keyStates[KEY_UP])
            vel.y = -JUMP_FORCE * 1.4f; // Super Jump
        else
	        vel.y = -JUMP_FORCE;        // Normal Jump
        isGrounded = false;
    }
}

void Player::UpdateAnimation()
{
    switch (state)
    {
    case IDLE:
        currentFrame = 0;                                                  
        timer.reset();
        break;

    case MOVE:
        p_WALK_FRAMES = keyStates[KEY_RIGHT] ? WALK_RIGHT_FRAMES : WALK_LEFT_FRAMES;
	    CycleFrames(p_WALK_FRAMES, 4);
	    break;

    case JUMP:
        if (keyStates[KEY_LEFT])        currentFrame = 16;
        else if (keyStates[KEY_RIGHT])  currentFrame = 14;
        else                            currentFrame = 9;
        break;

    case FALL:
        if (keyStates[KEY_LEFT])        currentFrame = 16;
        else if (keyStates[KEY_RIGHT])  currentFrame = 14;
        else                            currentFrame = 10;
        break;
    case DEAD:
        PlayDieAnimation();
        break;
	default:
        ;
    }
}

void Player::PlayDieAnimation()
{
    const float timing = (dieFrame < 18) ? animationDuration * 0.75 : animationDuration * 4.0f;

    if (timer.hasElapsed(timing))
    {
        dieFrame++;
        timer.reset();

        if (dieFrame >= 22)
        {
            SetState(GONE);
            return;
        }
    }

    if (dieFrame < 18)
        currentFrame = dieFrame % 3;        
    else
        currentFrame = 3 + (dieFrame - 18); 
}

void Player::UpdateGliding()
{
    if (keyStates[KEY_SPACE] && !isGrounded && vel.y > 0)
    {
        vel.y *= 0.95f;
    }

    // If you want to implement the gliding like in the original game (press multiple times):
    // I just don't like it...
    /*
    static bool prevSpaceState = false;
    if (keyStates[KEY_SPACE] && !prevSpaceState && !isGrounded && vel.y > 0)
        vel.y *= 0.5f; 

    prevSpaceState = keyStates[KEY_SPACE];
    */
}

void Player::HandleInput(const int key, const bool keyPressed)
{
    for (int i = 0; i < KEY_COUNT; i++)
    {
        if (keys[i] == key)
        {
            keyStates[i] = keyPressed;
            break;
        }
    }
}
