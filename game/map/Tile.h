#pragma once

namespace Tmpl8
{
    enum Nuance { ORANGE, GREEN, YELLOW, BLUE };
    uint constexpr ORANGES[6] = { 0xffcc00, 0xffaa00, 0xff8800, 0xff6600, 0xff4400, 0xff2200 };
    uint constexpr GREENS[6] = { 0x00dd00, 0x00bb00, 0x009900, 0x007700, 0x005500, 0x003300 };

    enum TileType
    {
        EMPTY = 0,
        TL = 1,
        TR = 2,
        Horizontal = 3,
        HorizontalEdgeL = 4,
        HorizontalEdgeR = 5,
        BR = 6,
        BL = 7,
        Vertical = 8,
        VerticalConnectionRight = 9,
        VerticalConnectionLeft = 10,
        BOMB = 11
    };

    class Tile
    {
    public:
        Tile(TileType type, int row, int col, Nuance nuance);
        ~Tile() = default;

        void Draw(Surface* tileset, Surface* target);

        [[nodiscard]] TileType GetType() const { return tileType; }
        [[nodiscard]] int GetRow() const { return tileRow; }
        [[nodiscard]] int GetCol() const { return tileCol; }

    private:
        TileType tileType;
        int tileRow;
        int tileCol;
        uint tileColor;  // For future use
        Nuance nuanceType;

        [[nodiscard]] int2 GetSourcePosition() const;
        [[nodiscard]] int2 GetDestPosition() const;
        static uint ConvertColorTo(uint pixel, Nuance targetNuance);
    };
}