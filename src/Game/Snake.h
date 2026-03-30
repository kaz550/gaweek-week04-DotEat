#pragma once
#include <vector>
#include "GridPos.h"

class Snake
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
    void UpdateDirection(Direction dir);
    void Move();
    void Grow();
    void Draw(int fieldX, int fieldY, int cellSize) const;

    const GridPos& GetHead() const;
    int GetLength() const;
    bool Occupies(const GridPos& pos) const;
    bool CheckSelfCollision() const;

private:
    GridPos GetNextHeadPosition() const;
    bool IsOpposite(Direction a, Direction b) const;

private:
    std::vector<GridPos> m_segments;
    Direction m_direction = Direction::Right;
    Direction m_nextDirection = Direction::Right;
    bool m_growPending = false;
};