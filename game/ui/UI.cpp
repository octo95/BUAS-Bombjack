#include "precomp.h"
#include "game/ui/UI.h"
#include "game/Util.h"

using namespace Tmpl8;

UI::UI()
{
	fontGlobal = new Sprite(new Surface("assets/ui/img_font_global.png"), 37);
	fontScore = new Sprite(new Surface("assets/ui/img_font_score.png"), 7);
	UISurface = new Surface(SCRWIDTH, SCRHEIGHT);
}

UI::~UI()
{
	delete fontGlobal;
	delete UISurface;
}

void UI::Init()
{
    score = 0;
    for (int i = 0; i < MAX_POPUPS; i++)
    {
        popups[i].active = false;
    }
    UISurface->Clear(0);
}

void UI::Update(const float deltaTime)
{
    UISurface->Clear(0);
    const float2 spacing = float2(50.0f, 5.0f) * UPSCALE;

    // SIDE-ONE
    const Text sideText = { "SIDE-ONE", fontGlobal, 3.0f };
    DisplayText(sideText, spacing, UISurface);

    // SCORE
    const Text scoreText = { std::to_string(score), fontGlobal, 3.0f };
    const float2 scorePos = float2(spacing.x + CalculateTextWidth(sideText) - CalculateTextWidth(scoreText), spacing.y * UPSCALE);
    DisplayText(scoreText, scorePos, UISurface);

    // BOMBJACK
    const Text bombJackText = { "BOMBJACK", fontGlobal, 8.0f };
    const float2 bombJackPos = float2(spacing.x / 2 + CalculateTextWidth(sideText) + 30 * UPSCALE, spacing.y);
    DisplayText(bombJackText, bombJackPos, UISurface);

    // POPUPS
    for (int i = 0; i < MAX_POPUPS; i++)
    {
        if (popups[i].active)
        {
            Text popupText = { std::to_string(popups[i].amount), fontScore, 2.0f };
            DisplayText(popupText, popups[i].pos, UISurface);

            if (popups[i].timer.elapsed() >= 0.5f)
                popups[i].active = false;
        }
    }
}

void UI::IncrementScoreAt(const float2 pos, const int amount)
{
    score += amount;

    // Find first inactive slot
    for (int i = 0; i < MAX_POPUPS; i++)
    {
        if (!popups[i].active)
        {
            popups[i].pos = pos;
            popups[i].amount = amount;
            popups[i].timer.reset();
            popups[i].active = true;
            break;
        }
    }
}

float UI::CalculateTextWidth(const Text& text) const
{
    float width = 0;
    for (const char c : text.content)
    {
        if (CharToFrameIndex(text.font, c) >= 0)
            width += (float)text.font->GetWidth() * text.size;
    }
    return width;
}


void UI::Render(Surface* sfc) const
{
    UISurface->CopyTo(sfc, 0, 0);
}

void UI::DisplayText(const Text& text, const float2 textPos, Surface* sfc) const
{
    // Text anchor-aligned to the right by default.
    float2 offset = float2(0.0f, 0.0f);

	// If the font is scored then it's centered in the middle.
    if (text.font == fontScore) 
        offset = - float2(CalculateTextWidth(text), (float)text.font->GetHeight()) / 2.0f;

    for (int i = 0; i < text.content.size(); i++)
    {
        const int frameIndex = CharToFrameIndex(text.font, text.content[i]);

        // Space exception
        if (text.content[i] == ' ')
        {
            offset.x += (float)text.font->GetWidth() * text.size;
            continue;
        }

        // Draw characters
        if (frameIndex >= 0)
        {
            text.font->SetFrame(frameIndex);
            text.font->DrawScaled(float2(textPos.x + offset.x, textPos.y),text.font->GetSize() * text.size, sfc);
            offset.x += (float)text.font->GetWidth() * text.size;
        }
    }
}


int UI::CharToFrameIndex(const Sprite* font, const char c) const
{
    // Score font
    if (font == fontScore)
    {
        if (c >= '0' && c <= '9')   return c - '0';
        if (c == 'x')               return 10;
        return -1;
    }

    // Global font by default
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    if (c == '-') return 36;
    return -1;
}
