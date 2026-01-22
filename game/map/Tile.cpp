#include "precomp.h"
#include "game/map/Tile.h"
#include "game/Util.h"

using namespace Tmpl8;

Tile::Tile(const TileType type, const int row, const int col, const Nuance nuance) : tileColor(0)
{
	tileType = type;
	tileRow = row;
	tileCol = col;
	nuanceType = nuance;
}

void Tile::Draw(Surface* tileset, Surface* target)
{
    if (tileType == EMPTY) return;

    const int2 srcPos = GetSourcePosition();
    const int2 destPos = GetDestPosition();

    const uint* src = tileset->pixels + srcPos.x + srcPos.y * tileset->width;
    uint* dst = target->pixels + destPos.x + destPos.y * target->width;

    for (int y = 0; y < TILE_SIZE; y++)
    {
        for (int x = 0; x < TILE_SIZE; x++)
        {
            dst[x] = ConvertColorTo(src[x], nuanceType);
        }
        src += tileset->width;
        dst += target->width;
    }
}

int2 Tile::GetSourcePosition() const
{
    const int tileIndex = tileType - 1;
    return int2((tileIndex % 5), (tileIndex / 5)) * TILE_SIZE;
}

int2 Tile::GetDestPosition() const
{
    return int2(tileCol, tileRow) * TILE_SIZE;
}

uint Tile::ConvertColorTo(const uint pixel, const Nuance targetNuance)
{
    // Color shades
    constexpr uint ORANGE_SHADES[6] = { 0xffcc00, 0xffaa00, 0xff8800, 0xff6600, 0xff4400, 0xff2200 };
    constexpr uint GREEN_SHADES[6] = { 0x00dd00, 0x00bb00, 0x009900, 0x007700, 0x005500, 0x003300 };
    constexpr uint YELLOW_SHADES[6] = { 0xffff00, 0xeeee00, 0xdddd00, 0xcccc00, 0xbbbb00, 0xaaaa00 };
    constexpr uint BLUE_SHADES[6] = { 0x00ccff, 0x00aaff, 0x0088ff, 0x0066ff, 0x0044ff, 0x0022ff };

    // Which shade of color is it
    int shadeIndex = -1;
    for (int i = 0; i < 6; i++)
    {
        if (pixel == ORANGE_SHADES[i])
        {
            shadeIndex = i;
            break;
        }
    }

    // Convert to target color if found orange pixel
    if (shadeIndex != -1)
    {
        switch (targetNuance)
        {
        case ORANGE: return pixel;  // If the nuance is already orange no need to change it.
        case GREEN:  return GREEN_SHADES[shadeIndex];
        case YELLOW: return YELLOW_SHADES[shadeIndex];
        case BLUE:   return BLUE_SHADES[shadeIndex];
        }
    }

    // Return pixel if not orange
    return pixel;
}