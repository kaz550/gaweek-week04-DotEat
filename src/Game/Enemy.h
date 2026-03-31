#pragma once
#include "GridPos.h"

class TileMap;

class Enemy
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
    bool Step(const TileMap& map);

    GridPos GetPosition() const;
    Direction GetDirection() const;
    void Draw(int fieldX, int fieldY, int cellSize) const;

private:
    GridPos GetNextPosition_(Direction dir) const;
    bool CanMove_(Direction dir, const TileMap& map) const;
    Direction GetOppositeDirection_(Direction dir) const;
    Direction ChooseNextDirection_(const TileMap& map) const;

private:
    GridPos m_pos{};
    Direction m_direction = Direction::Left;
};