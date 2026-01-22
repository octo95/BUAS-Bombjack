#pragma once

namespace Tmpl8
{

	enum EntityState
	{
		APPEAR,
		INITIALIZE,
		MOVE,
		JUMP,
		TURN,
		FALL,
		IDLE,
		DEAD,
		GONE
	};

	enum EntityDirection
	{
		NONE,
		UP,
		RIGHT,
		DOWN,
		LEFT
	};

	class Entity
	{
	public:
		// Constructors
		Entity();
		virtual ~Entity();

		// Virtual methods
		virtual void Init();
		virtual void Load() {}
		virtual void Update(float const deltaTime)
		{
			UpdateGravity(deltaTime);
			UpdateMovement(deltaTime);
			UpdateAnimation();
		}

		virtual void Laugh(const float laughingSpeed) {}
		virtual void Render(Surface* sfc);
		virtual void OnLeaveState(EntityState /*oldState*/, EntityState /*newState*/) {}
		virtual void OnEnterState(EntityState /*newState*/) {}
		virtual void UpdateMovement(float const /*deltaTime*/) {}
		virtual void UpdateAnimation() {}

		// Methods
		void SetState(EntityState newState);
		void PlaySpawnAnimation(Surface* sfc);
		void UpdateGravity(float deltaTime);

		// Getters
		inline float2 GetPosition() const { return pos; }
		inline float2 GetVelocity() const { return vel; }
		inline float2 GetHitboxSize() const { return hitboxSize; }
		inline float2 GetHitboxOffset() const { return hitboxOffset; }
		inline EntityState GetState() const { return state; }
		inline EntityDirection GetDirection() const { return direction; }
		inline bool HasAppeared() const { return hasAppeared; }
		inline Sprite* GetSprite() const { return sprite; }

		// Setters
		inline void SetPosition(const float2 newPos) { pos = newPos; }
		inline void SetVelocity(const float2 newVel) { vel = newVel; }
		inline void ResetVerticalVelocity() { vel.y = 0; }

		// Physics constants
		static constexpr float GRAVITY = 980.0f;
		static constexpr float MAX_FALL_SPEED = 500.0f;

	protected:
		// Animation helpers
		void CycleFrames(const int* frames, int frameCount);

		// Attributes
		float2 pos;
		float2 spawnPos;
		float2 vel;
		Sprite* sprite;
		Sprite* spawnAnimation;
		float speed;

		// Hitbox
		float2 hitboxSize;
		float2 hitboxOffset;

		// Animation
		Timer timer;
		float animationDuration;
		int spawnFrame;
		int currentFrame;
		int animationStep;

		// Spawn animation
		bool hasAppeared;
		float spawnAnimationTimer;

		// State
		EntityDirection direction;
		EntityState state;
	};
}