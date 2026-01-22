#pragma once

namespace Tmpl8
{
	class UI
	{
	public:
		struct Text
		{
			string content;
			Sprite* font;
			float size;
		};

		UI();
		~UI();
		void Init();
		void Update(float deltaTime);
		void Render(Surface* sfc) const;

		void IncrementScoreAt(float2 pos, int amount);
		void DisplayText(const Text& text, float2 textPos, Surface* sfc) const;

		// Getters / Setters
		[[nodiscard]] int GetScore() const { return score; }
		void IncrementScore(const int amount) { score += amount; }

	private:
		struct PopupData
		{
			float2 pos;
			int amount;
			Timer timer;
			bool active;
		};

		int CharToFrameIndex(const Sprite* font, char c) const;
		[[nodiscard]] float CalculateTextWidth(const Text& text) const;

		static constexpr int MAX_POPUPS = 10;
		PopupData popups[MAX_POPUPS];
		Timer popupTimer;
		Sprite* fontGlobal;
		Sprite* fontScore;
		Surface* UISurface;
		int score;
	};
}