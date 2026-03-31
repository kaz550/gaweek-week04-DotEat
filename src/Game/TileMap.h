#pragma once
#include "GridPos.h"

class TileMap
{
public:
    enum class Tile
    {
        Empty,
        Wall,
        Dot
    };

public:
    static constexpr int WIDTH = 21;
    static constexpr int HEIGHT = 21;

public:
    void Load();

    bool IsInside(const GridPos& pos) const;
    bool IsWall(const GridPos& pos) const;
    bool HasDot(const GridPos& pos) const;
    bool CollectDot(const GridPos& pos);

    int GetRemainingDotCount() const;
    GridPos GetPlayerStart() const;

    void Draw(int fieldX, int fieldY, int cellSize) const;

private:
    void LoadFromText_();

private:
    Tile m_tiles[HEIGHT][WIDTH]{};
    GridPos m_playerStart{ 1, 1 };
    int m_remainingDots = 0;
};