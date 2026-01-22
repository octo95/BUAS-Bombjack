#include "precomp.h"
#include "game/managers/TileManager.h"
#include "game/map/Tile.h"
#include "game/Util.h"

using namespace Tmpl8;

TileManager::TileManager() : pos(0)
{
	TileManagerSurface = new Surface(TILEMAP_SIZE * TILE_SIZE, TILEMAP_SIZE * TILE_SIZE);
	tileSheetSurface = nullptr;
	TileManagerSurface->Clear(0);

	// Initialize tile array
	for (int i = 0; i < TILEMAP_SIZE * TILEMAP_SIZE; i++)
	{
		tiles[i] = nullptr;
	}
}

TileManager::~TileManager()
{
    ClearTiles();
    delete TileManagerSurface;
    delete tileSheetSurface;
}

void TileManager::Init(const int tileData[TILEMAP_SIZE][TILEMAP_SIZE], const Nuance tileColor)
{
    // Only load tileset once
    if (!tileSheetSurface) tileSheetSurface = new Surface("assets/map/img_tileset.png");

    Surface* unscaledSurface = new Surface(TILEMAP_SIZE * TILE_SIZE, TILEMAP_SIZE * TILE_SIZE);
    unscaledSurface->Clear(0);

    // Delete old tiles
    ClearTiles();

    // Create new tiles and draw to the UNSCALED surface
    for (int row = 0; row < TILEMAP_SIZE; row++)
    {
        for (int col = 0; col < TILEMAP_SIZE; col++)
        {
            const TileType tileType = static_cast<TileType>(tileData[row][col]);

            if (IsSolidTile(tileType))
            {
                const int index = row * TILEMAP_SIZE + col;
                tiles[index] = new Tile(tileType, row, col, tileColor);
                tiles[index]->Draw(tileSheetSurface, unscaledSurface);  // Draw to unscaled
            }
        }
    }

    // Scale the surface
    Surface* scaled = CreateScaledSurface(unscaledSurface);
    delete unscaledSurface;

    TileManagerSurface = scaled;

    // Position TileManager
    pos = GetBgPos();
}

void TileManager::Render(Surface* sfc) const
{
    TileManagerSurface->CopyTo(sfc, pos);
}

void TileManager::ClearTiles()
{
    for (int i = 0; i < TILEMAP_SIZE * TILEMAP_SIZE; i++)
    {
        delete tiles[i];
        tiles[i] = nullptr;
    }
}