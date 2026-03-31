#pragma once
#include "GridPos.h"

class TileMap;

class Player
{
public:
    enum class Direction
    {
        Up,
        Down,
        Left,
        Right
    };

public:
    void Reset(const GridPos& startPos);
    bool TryMove(Direction dir, const TileMap& map);

    GridPos GetPosition() const;
    void Draw(int fieldX, int fieldY, int cellSize) const;

private:
    GridPos GetNextPosition_(Direction dir) const;

private:
    GridPos m_pos{};
    Direction m_direction = Direction::Left;
};