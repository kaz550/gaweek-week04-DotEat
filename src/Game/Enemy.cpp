#include "Enemy.h"
#include "TileMap.h"
#include "DxLib.h"
#include <cstdlib>
#include <vector>

void Enemy::Reset(const GridPos& startPos)
{
    m_startPos = startPos;
    m_pos = startPos;
    m_direction = Direction::Left;
    m_state = State::Normal;
}

bool Enemy::Step(const TileMap& map, const GridPos& targetPos)
{
    m_direction = ChooseNextDirection_(map, targetPos);

    if (!CanMove_(m_direction, map))
    {
        return false;
    }

    m_pos = GetNextPosition_(m_direction);
    return true;
}

void Enemy::SetState(State state)
{
    m_state = state;
}

Enemy::State Enemy::GetState() const
{
    return m_state;
}

GridPos Enemy::GetPosition() const
{
    return m_pos;
}

GridPos Enemy::GetStartPosition() const
{
    return m_startPos;
}

Enemy::Direction Enemy::GetDirection() const
{
    return m_direction;
}

void Enemy::Draw(int fieldX, int fieldY, int cellSize) const
{
    const int cx = fieldX + m_pos.x * cellSize + cellSize / 2;
    const int cy = fieldY + m_pos.y * cellSize + cellSize / 2;

    int color = GetColor(255, 80, 80);
    if (m_state == State::Frightened)
    {
        color = GetColor(80, 180, 255);
    }

    DrawTriangle(
        cx,
        cy - 10,
        cx - 10,
        cy + 10,
        cx + 10,
        cy + 10,
        color,
        TRUE
    );

    DrawCircle(cx - 4, cy - 1, 2, GetColor(255, 255, 255), TRUE);
    DrawCircle(cx + 4, cy - 1, 2, GetColor(255, 255, 255), TRUE);
}

GridPos Enemy::GetNextPosition_(Direction dir) const
{
    GridPos next = m_pos;

    switch (dir)
    {
    case Direction::Up:
        next.y -= 1;
        break;
    case Direction::Down:
        next.y += 1;
        break;
    case Direction::Left:
        next.x -= 1;
        break;
    case Direction::Right:
        next.x += 1;
        break;
    }

    return next;
}

bool Enemy::CanMove_(Direction dir, const TileMap& map) const
{
    return !map.IsWall(GetNextPosition_(dir));
}

Enemy::Direction Enemy::GetOppositeDirection_(Direction dir) const
{
    switch (dir)
    {
    case Direction::Up:
        return Direction::Down;
    case Direction::Down:
        return Direction::Up;
    case Direction::Left:
        return Direction::Right;
    case Direction::Right:
        return Direction::Left;
    }

    return Direction::Left;
}

Enemy::Direction Enemy::ChooseNextDirection_(const TileMap& map, const GridPos& targetPos) const
{
    std::vector<Direction> availableDirections;

    for (Direction dir : { Direction::Up, Direction::Down, Direction::Left, Direction::Right })
    {
        if (CanMove_(dir, map))
        {
            availableDirections.push_back(dir);
        }
    }

    if (availableDirections.empty())
    {
        return m_direction;
    }

    const Direction opposite = GetOppositeDirection_(m_direction);

    std::vector<Direction> preferredDirections;
    for (Direction dir : availableDirections)
    {
        if (dir != opposite)
        {
            preferredDirections.push_back(dir);
        }
    }

    const std::vector<Direction>& directionsToEvaluate =
        preferredDirections.empty() ? availableDirections : preferredDirections;

    std::vector<Direction> bestDirections;
    bestDirections.push_back(directionsToEvaluate[0]);

    int bestDistance = CalcManhattanDistance_(
        GetNextPosition_(directionsToEvaluate[0]),
        targetPos
    );

    for (size_t i = 1; i < directionsToEvaluate.size(); ++i)
    {
        const Direction dir = directionsToEvaluate[i];
        const GridPos nextPos = GetNextPosition_(dir);
        const int distance = CalcManhattanDistance_(nextPos, targetPos);

        if (m_state == State::Normal)
        {
            if (distance < bestDistance)
            {
                bestDistance = distance;
                bestDirections.clear();
                bestDirections.push_back(dir);
            }
            else if (distance == bestDistance)
            {
                bestDirections.push_back(dir);
            }
        }
        else
        {
            if (distance > bestDistance)
            {
                bestDistance = distance;
                bestDirections.clear();
                bestDirections.push_back(dir);
            }
            else if (distance == bestDistance)
            {
                bestDirections.push_back(dir);
            }
        }
    }

    if (bestDirections.size() == 1)
    {
        return bestDirections[0];
    }

    const int index = GetRand(static_cast<int>(bestDirections.size()) - 1);
    return bestDirections[index];
}

int Enemy::CalcManhattanDistance_(const GridPos& a, const GridPos& b) const
{
    return abs(a.x - b.x) + abs(a.y - b.y);
}