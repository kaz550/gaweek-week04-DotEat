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

    enum class State
    {
        Normal,
        Frightened
    };

public:
    void Reset(const GridPos& startPos);
    bool Step(const TileMap& map, const GridPos& targetPos);

    void SetState(State state);
    State GetState() const;

    GridPos GetPosition() const;
    GridPos GetStartPosition() const;
    Direction GetDirection() const;
    void Draw(int fieldX, int fieldY, int cellSize) const;

private:
    GridPos GetNextPosition_(Direction dir) const;
    bool CanMove_(Direction dir, const TileMap& map) const;
    Direction GetOppositeDirection_(Direction dir) const;
    Direction ChooseNextDirection_(const TileMap& map, const GridPos& targetPos) const;
    int CalcManhattanDistance_(const GridPos& a, const GridPos& b) const;

private:
    GridPos m_pos{};
    GridPos m_startPos{};
    Direction m_direction = Direction::Left;
    State m_state = State::Normal;
};