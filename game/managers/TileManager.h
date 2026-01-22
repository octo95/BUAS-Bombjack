#pragma once
#include "game/map/Tile.h"

namespace Tmpl8
{
    class TileManager
    {
    public:
        TileManager();
        ~TileManager();

        void Init(const int tileData[TILEMAP_SIZE][TILEMAP_SIZE], Nuance tileColor);
        void Render(Surface* sfc) const;
        void ClearTiles();

        inline float2 GetPosition() const { return pos; }
        inline float2 GetTileManagerPos() const { return pos; }

    private:
        Surface* TileManagerSurface;
        Surface* tileSheetSurface;
        float2 pos;
        Tile* tiles[TILEMAP_SIZE * TILEMAP_SIZE];
    };
}