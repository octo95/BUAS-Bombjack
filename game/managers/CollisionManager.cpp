#include "precomp.h"
#include "game/managers/CollisionManager.h"
#include "game/entities/Player.h"
#include "game/managers/TileManager.h"
#include "game/Util.h"
#include "game/managers/BombManager.h"
#include "game/managers/AI_Manager.h"
#include "game/entities/ais/AI_Mummy.h"
#include "game/entities/ais/AI_Bird.h"
#include "game/map/Level.h"

using namespace Tmpl8;

CollisionManager::CollisionManager(Level* l)
    : level(l)
{
    bombManager = level->GetBombManager();
    tileManager = level->GetTileManager();
    player = level->GetPlayer();
    aiManager = level->GetAIManager();
}

void CollisionManager::UpdatePlayerCollisions(const float2 oldPos) const
{
    float2 newPos = player->GetPosition();

    // Check horizontal movement
    const CollisionInfo hInfo = GetCollisionInfo(float2(newPos.x, oldPos.y), player->GetHitboxOffset(), player->GetHitboxSize());
    if ((player->GetVelocity().x > 0 && hInfo.right) || (player->GetVelocity().x < 0 && hInfo.left))
    {
        player->SetVelocity(float2(0.0f, player->GetVelocity().y));
        newPos.x = oldPos.x;
    }

    // Check vertical movement
    const CollisionInfo vInfo = GetCollisionInfo(float2(oldPos.x, newPos.y), player->GetHitboxOffset(), player->GetHitboxSize());
    if ((player->GetVelocity().y > 0 && vInfo.bottom) || (player->GetVelocity().y < 0 && vInfo.top))
    {
        newPos.y = oldPos.y;

        if (player->GetVelocity().y > 0)
        {
            player->SetGrounded(true);
            player->ResetVerticalVelocity();
        }
        else if (player->GetVelocity().y < 0)
        {
            player->ResetVerticalVelocity();
        }
    }
    else
    {
        player->SetGrounded(false);
    }

    for (int i = 0; i < aiManager->GetActiveAICount(); i++)
    {
        const Entity* ai = aiManager->GetAI(i);

        if (!ai->HasAppeared()) continue;
        const float2 playerHitboxPos = player->GetPosition() + player->GetHitboxOffset();
        const float2 aiHitboxPos = ai->GetPosition() + ai->GetHitboxOffset();

        const bool touchedAI = CheckAABB(playerHitboxPos, ScaleSize(player->GetHitboxSize()),aiHitboxPos, ScaleSize(ai->GetHitboxSize()));

        if (touchedAI)
        {
            player->SetState(DEAD);
        }
    }

    CheckBombCollision(newPos);
    player->SetPosition(newPos);
}



CollisionInfo CollisionManager::GetCollisionInfo(const float2 pos, const float2 hitboxOffset, const float2 hitboxSize) const
{
    CollisionInfo info = { false, false, false, false, false };

    // Convert to local coordinates
    const float2 localPos = WorldToLocalPos(pos, hitboxOffset, tileManager->GetTileManagerPos());
    const float2 scaledSize = ScaleSize(hitboxSize);

    // Define points to check
    const int tileLeft = WorldToTile(localPos.x);
    const int tileRight = WorldToTile(localPos.x + scaledSize.x);
    const int tileTop = WorldToTile(localPos.y);
    const int tileBottom = WorldToTile(localPos.y + scaledSize.y);
    const int tileMidX = WorldToTile(localPos.x + scaledSize.x / 2.0f);
    const int tileMidY = WorldToTile(localPos.y + scaledSize.y / 2.0f);

    // Check each side
    info.left = 
        IsSolidTile(level->GetTileAt(tileTop, tileLeft)) ||
        IsSolidTile(level->GetTileAt(tileMidY, tileLeft)) ||
        IsSolidTile(level->GetTileAt(tileBottom, tileLeft));

    info.right = 
        IsSolidTile(level->GetTileAt(tileTop, tileRight)) ||
        IsSolidTile(level->GetTileAt(tileMidY, tileRight)) ||
        IsSolidTile(level->GetTileAt(tileBottom, tileRight));

    info.top = 
        IsSolidTile(level->GetTileAt(tileTop, tileLeft)) ||
        IsSolidTile(level->GetTileAt(tileTop, tileMidX)) ||
        IsSolidTile(level->GetTileAt(tileTop, tileRight));

    info.bottom = 
        IsSolidTile(level->GetTileAt(tileBottom, tileLeft)) ||
        IsSolidTile(level->GetTileAt(tileBottom, tileMidX)) ||
        IsSolidTile(level->GetTileAt(tileBottom, tileRight));

    info.grounded = info.bottom;

    return info;
}

void CollisionManager::CheckBombCollision(const float2 playerPos) const
{
    // Convert to tile coordinates
    const float2 localPos = WorldToLocalPos(playerPos, player->GetHitboxOffset(), tileManager->GetTileManagerPos());
    const float2 hitboxSize = ScaleSize(player->GetHitboxSize());

    // Check the tiles the player occupies
    const int tileLeft = WorldToTile(localPos.x);
    const int tileRight = WorldToTile(localPos.x + hitboxSize.x);
    const int tileTop = WorldToTile(localPos.y);
    const int tileBottom = WorldToTile(localPos.y + hitboxSize.y);

    // Check all tiles the player overlaps
    for (int row = tileTop; row <= tileBottom; row++)
    {
        for (int col = tileLeft; col <= tileRight; col++)
        {
            int bombRow, bombCol;
            if (CheckTilesAroundBomb(row, col, bombRow, bombCol))
            {
                bombManager->CollectBomb(bombRow, bombCol);
            }
        }
    }
}

// Bombs are 2x2 tiles so we need to check the other tiles around the one where they are placed
bool CollisionManager::CheckTilesAroundBomb(const int row, const int col, int& outBombRow, int& outBombCol) const
{
    const int bombRowStart = row - 1;
    const int bombRowEnd = row;
    const int bombColStart = col - 1;
    const int bombColEnd = col;

    for (int bombRow = bombRowStart; bombRow <= bombRowEnd; bombRow++)
    {
        for (int bombCol = bombColStart; bombCol <= bombColEnd; bombCol++)
        {
            // Skip invalid tile positions
            if (bombRow < 0 || bombCol < 0) continue;

            const float2 bombGridPos = float2((float)bombCol, (float)bombRow) * TILE_SIZE;
            if (bombManager->HasBombAtPosition(bombGridPos))
            {
                outBombRow = bombRow;
                outBombCol = bombCol;
                return true;
            }
        }
    }
    return false;
}
void CollisionManager::UpdateAICollisions() const
{
    for (int i = 0; i < aiManager->GetActiveAICount(); i++)
    {
        Entity* entity = aiManager->GetAI(i);

        if (!entity->HasAppeared()) continue;

        AI_Mummy* mummy = dynamic_cast<AI_Mummy*>(entity);
        AI_Bird* bird = dynamic_cast<AI_Bird*>(entity);

        if (mummy)
        {
            ApplyMummyCollisionLogic(mummy);
        }
        else if (bird)
        {
            ApplyBirdCollisionLogic(bird);
        }
    }
}

void CollisionManager::ApplyBirdCollisionLogic(AI_Bird* bird) const
{
    if (!bird) return;

    const float2 currentPos = bird->GetPosition();
    const float2 hitboxOffset = bird->GetHitboxOffset();
    const float2 hitboxSize = bird->GetHitboxSize();
    const EntityDirection dir = bird->GetDirection();

    const CollisionInfo info = GetCollisionInfo(currentPos, hitboxOffset, hitboxSize);

    const bool movingHorizontally = (dir == RIGHT || dir == LEFT);
    const bool movingVertically = (dir == UP || dir == DOWN);

    const bool hitHorizontalWall = (dir == RIGHT && info.right) || (dir == LEFT && info.left);
    const bool hitVerticalWall = (dir == DOWN && info.bottom) || (dir == UP && info.top);

    const bool hitWall = (movingHorizontally && hitHorizontalWall) || (movingVertically && hitVerticalWall);

    if (hitWall)
        bird->SetTouchedWall(true);
}
void CollisionManager::ApplyMummyCollisionLogic(AI_Mummy* mummy) const
{
    const EntityState state = mummy->GetState();

    // Skip during turn animation
    if (state == TURN) return;

    const float2 hitboxOffset = mummy->GetHitboxOffset();
    const float2 hitboxSize = mummy->GetHitboxSize();
    const float2 currentPos = mummy->GetPosition();
    const EntityDirection dir = mummy->GetDirection();

    // Check ground and edge positions
    const float2 groundCheckPos = currentPos + float2(0.0f, 5.0f);
    const float2 posLeftBelow = currentPos + float2(-TILE_SIZE, TILE_SIZE) * UPSCALE;
    const float2 posRightBelow = currentPos + float2(TILE_SIZE, TILE_SIZE) * UPSCALE;

    const CollisionInfo infoWalls = GetCollisionInfo(currentPos, hitboxOffset, hitboxSize);
    const CollisionInfo infoGround = GetCollisionInfo(groundCheckPos, hitboxOffset, hitboxSize);
    const CollisionInfo infoLeftBelow = GetCollisionInfo(posLeftBelow, hitboxOffset, hitboxSize);
    const CollisionInfo infoRightBelow = GetCollisionInfo(posRightBelow, hitboxOffset, hitboxSize);

    // Handle gravity and falling
    if (!infoGround.bottom)
    {
        mummy->SetState(FALL);
    }
    else if (state == FALL)
    {
        mummy->SetState(MOVE);
    }

    // Handle edge and wall detection during movement
    if (state == MOVE)
    {
        const bool leftEdge = !infoLeftBelow.bottom;
        const bool rightEdge = !infoRightBelow.bottom;
        const bool atEdge = (dir == LEFT && leftEdge) || (dir == RIGHT && rightEdge);
        const bool wall = (dir == RIGHT && infoWalls.right) || (dir == LEFT && infoWalls.left);

        if (!atEdge && mummy->IsIgnoringEdge())
        {
            mummy->SetIgnoringEdge(false);
        }

        if (atEdge && !mummy->IsIgnoringEdge())
        {
            if (rand() % 100 < 40)
            {
                mummy->SetIgnoringEdge(true);
            }
            else
            {
                mummy->SetState(TURN);
            }
        }
        else if (wall)
        {
            mummy->SetState(TURN);
            mummy->SetIgnoringEdge(false);
        }
    }
}