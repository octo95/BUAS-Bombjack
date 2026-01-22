#include "precomp.h"
#include "Entity.h"

using namespace Tmpl8;

Entity::Entity() :
	vel(0.0f),
	sprite(nullptr),
	spawnAnimation(nullptr),
	speed(0.0f),
	hitboxOffset(6.0f),
	hasAppeared(false),
	direction(NONE)
{
	spawnAnimation = new Sprite(new Surface("assets/objects/img_appear_animation.png"), 4);
}

void Entity::Init()
{
	vel = float2(0.0f, 0.0f);
	spawnFrame = 0;
	currentFrame = 0;
	animationStep = 0;
	timer.reset();
	hasAppeared = false;
}

Entity::~Entity()
{
	delete sprite;
	delete spawnAnimation;
}

void Entity::Render(Surface* sfc)
{
	if (state == APPEAR && !hasAppeared)
	{
		PlaySpawnAnimation(sfc);
		return;
	}

	if (!sprite) return;
	sprite->SetFrame(currentFrame);
	sprite->DrawScaled(pos, sprite->GetSize() * UPSCALE, sfc);
}

void Entity::PlaySpawnAnimation(Surface* sfc)
{
	if (timer.hasElapsed(animationDuration * 0.75f))
	{
		spawnFrame++;
		timer.reset();

		if (spawnFrame >= 4)
		{
			hasAppeared = true;
			SetState(INITIALIZE);
			return;
		}
	}

	spawnAnimation->SetFrame(spawnFrame);
	spawnAnimation->DrawScaled(pos - sprite->GetSize() / 2.0f, spawnAnimation->GetSize() * UPSCALE, sfc);
}

void Entity::UpdateGravity(const float deltaTime)
{
    // Apply vertical gravity to vel
    vel.y += GRAVITY * deltaTime;

    // Clamp vertical vel
    if (vel.y > MAX_FALL_SPEED)
        vel.y = MAX_FALL_SPEED;

    // Update vertical pos
    pos.y += vel.y * deltaTime;
}

void Entity::SetState(const EntityState newState)
{
	if (state == newState) return;
	OnLeaveState(state, newState);
	state = newState;
	timer.reset();
	animationStep = 0;
	OnEnterState(newState);
}

void Entity::CycleFrames(const int* frames, const int frameCount)
{
	if (timer.hasElapsed(animationDuration))
	{
		animationStep = (animationStep + 1) % frameCount;
		timer.reset();
	}
		currentFrame = frames[animationStep];
}

