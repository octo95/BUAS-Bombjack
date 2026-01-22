#include "precomp.h"
#include "game/entities/Bomb.h"
#include "game/Util.h"

using namespace Tmpl8;

int Bomb::activeBombs = 0;

Bomb::Bomb(const float2 position)
{
	pos = position;
	sprite = new Sprite(new Surface("assets/objects/img_bomb.png"), 6);
	state = BOMB_IDLE;
	animationDuration = 0.1f;
	activeBombs++;
    animationStep = 0;
}

Bomb::~Bomb()
{
    activeBombs--;
}

void Bomb::Render(Surface* target)
{
    if (!sprite) return;

    UpdateAnimation(state);

    const float2 renderPos = pos * UPSCALE + GetBgPos();
    const float2 renderSize = sprite->GetSize() * UPSCALE;

    sprite->SetFrame(currentFrame);
    sprite->DrawScaled(renderPos, renderSize, target);
}

void Bomb::UpdateAnimation(const BombState newState)
{
    switch (newState)
    {
    case BOMB_IDLE:
        currentFrame = 0;                                                  
        break;

    case BOMB_FUSING:
	{
        CycleFrames(FUSING_FRAMES, 2);
        break;

	}
    case BOMB_COLLECTED:
        if (currentFrame < 3)
        {
            currentFrame = 3;
            timer.reset();
        }
        else if (timer.hasElapsed(animationDuration))
        {
            currentFrame++;
            if (currentFrame >= 5)
            {
                SetState(BOMB_GONE);
            }
            else
            {
                timer.reset();  
            }
        }
        break;
	default:;
    }
}