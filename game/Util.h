#pragma once

namespace Tmpl8
{
    inline Surface* CreateScaledSurface(Surface* sfc)
    {
        const int scaledWidth = sfc->width * UPSCALE;
        const int scaledHeight = sfc->height * UPSCALE;

        Surface* scaledSurface = new Surface(scaledWidth, scaledHeight);
        Sprite* temp = new Sprite(sfc, 1);

        temp->DrawScaled(0, 0, scaledWidth, scaledHeight, scaledSurface);

        return scaledSurface;
    }

    inline Surface* CreateScaledSurface(const char* path)
    {
        return CreateScaledSurface(new Surface(path));
    }

    inline float2 ScaleSize(const float2 size)
    {
        return size * UPSCALE;
    }

    inline int ScaledTileSize()
    {
        return TILE_SIZE * UPSCALE;
    }

    inline int WorldToTile(const float worldCoord)
    {
        return static_cast<int>(worldCoord) / ScaledTileSize();
    }

    inline float2 WorldToLocalPos(const float2 worldPos, const float2 hitboxOffset, const float2 TileManagerPos)
    {
        return (worldPos + hitboxOffset) - TileManagerPos;
    }


    inline bool IsSolidTile(const int tileValue) { return tileValue > 0 && tileValue != 11; }
    inline bool IsBombTile(const int tileValue) { return tileValue == 11; }

    inline float2 GetTilePos(const float2 worldPos)
    {
        return worldPos * TILE_SIZE;
    }

    inline float2 GetTilePos(const int row, const int col)
    {
        return float2(static_cast<float>(col), static_cast<float>(row)) * TILE_SIZE;
    }
    inline float2 GetBgPos()
    {
        return float2(SCRWIDTH - (224 * UPSCALE), SCRHEIGHT - (224 * UPSCALE)) / 2.0f - TILE_SIZE * UPSCALE;
    }

    inline float2 TileToLevelPos(const int2 tilePos)
    {
        return (float2(static_cast<float>(tilePos.x), static_cast<float>(tilePos.y)) * TILE_SIZE) * UPSCALE + GetBgPos() - TILE_SIZE * UPSCALE;
    }

    inline bool CheckAABB(const float2 pos1, const float2 size1, const float2 pos2, const float2 size2)
    {
        return (pos1.x < pos2.x + size2.x &&
            pos1.x + size1.x > pos2.x &&
            pos1.y < pos2.y + size2.y &&
            pos1.y + size1.y > pos2.y);
    }

}