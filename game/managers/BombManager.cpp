#include "precomp.h"
#include "game/managers/BombManager.h"
#include "game/Util.h"
#include "game/ui/UI.h"

using namespace Tmpl8;

BombManager::BombManager(UI* u) :
	ui(u),
	bombCount(0)
{
	currentFusingIndex = -1; // Add this to track which bomb is fusing
	for (int i = 0; i < MAX_BOMBS; i++)
	{
		bombs[i] = nullptr;
	}
}

BombManager::~BombManager()
{
    ClearAllBombs();
}

void BombManager::Init(const int tileData[TILEMAP_SIZE][TILEMAP_SIZE])
{
    ClearAllBombs();
    currentFusingIndex = -1;  // Reset fusing index

    int bombsFound = 0;
    for (int row = 0; row < 30; row++)
    {
        for (int col = 0; col < 30; col++)
        {
            if (bombCount >= MAX_BOMBS) return;

            if (IsBombTile(tileData[row][col]))
            {
                bombsFound++;
                const float2 bombPos = float2((float)col * TILE_SIZE, (float)row * TILE_SIZE);
                bombs[bombCount] = new Bomb(bombPos);
                bombCount++;
            }
        }
    }
}

//This function was made with Claude AI assistance.
void BombManager::CollectBomb(const int row, const int col)
{
    // Find the bomb at the given tilePos
    for (int i = 0; i < bombCount; i++)
    {
        // Bomb not at Player pos -> check next
        if (bombs[i] == nullptr || !IsBombAtPlayerPos(GetTilePos(row, col), i)) continue;

        // If the bomb is gone -> return
        if (bombs[i]->GetState() == BOMB_COLLECTED || bombs[i]->GetState() == BOMB_GONE)
            return;

        const bool wasFusing = (bombs[i]->GetState() == BOMB_FUSING);


        // Bomb found -> collect it + set next bomb to fuse + increment score
        bombs[i]->SetState(BOMB_COLLECTED);
        const float2 bombScreenPos = (bombs[i]->GetPosition() + bombs[i]->GetSprite()->GetSize() / 2.0f) * UPSCALE + GetBgPos();

        const int scoreAmount = wasFusing ? 200 : 100;
        ui->IncrementScoreAt(bombScreenPos, scoreAmount);

        SetNextFusingBomb(i);
        return;
    }
}

void BombManager::SetNextFusingBomb(const int collectedIndex)
{
    // If it's the first bomb collected, initialize currentFusingIndex
    if (currentFusingIndex == -1) currentFusingIndex = collectedIndex;

    // For the next bombs
    if (currentFusingIndex == collectedIndex)
    {
        for (int i = 1; i < bombCount; i++)
        {
            // Circular array indexing (to wrap around when bombs get collected)
            const int bombToCheck = (collectedIndex + i) % bombCount;

            // Bomb null / gone -> check next
            if (bombs[bombToCheck] == nullptr || bombs[bombToCheck]->GetState() == BOMB_GONE) continue;

            // Valid bomb found -> set to fuse
            currentFusingIndex = bombToCheck;
            bombs[bombToCheck]->SetState(BOMB_FUSING);
            break;
        }
    }
}

bool BombManager::HasBombAtPosition(const float2 pos) const
{
    for (int i = 0; i < bombCount; i++)
    {
        if (bombs[i] != nullptr)
        {
            const float2 bombPos = bombs[i]->GetPosition();
            if (abs(bombPos.x - pos.x) < 1.0f &&
                abs(bombPos.y - pos.y) < 1.0f)
            {
                return true;
            }
        }
    }
    return false;
}


void BombManager::Render(Surface* target)
{
    for (int i = 0; i < bombCount; i++)
    {
        if (bombs[i] != nullptr)
        {
            if (bombs[i]->GetState() == BOMB_GONE)
                RemoveBomb(i);
            else
                bombs[i]->Render(target);
        }
    }
}

void BombManager::ClearAllBombs()
{
    for (int i = 0; i < bombCount; i++)
    {
        RemoveBomb(i);
    }
    bombCount = 0;
}