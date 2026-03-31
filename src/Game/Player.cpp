#include "Player.h"
#include "TileMap.h"
#include "DxLib.h"

void Player::Reset(const GridPos& startPos)
{
    m_pos = startPos;
    m_direction = Direction::Left;
    m_desiredDirection = Direction::Left;
}

void Player::SetDesiredDirection(Direction dir)
{
    m_desiredDirection = dir;
}

bool Player::Step(const TileMap& map)
{
    if (CanMove_(m_desiredDirection, map))
    {
        m_direction = m_desiredDirection;
    }

    if (!CanMove_(m_direction, map))
    {
        return false;
    }

    m_pos = GetNextPosition_(m_direction);
    return true;
}

GridPos Player::GetPosition() const
{
    return m_pos;
}

Player::Direction Player::GetDirection() const
{
    return m_direction;
}

void Player::Draw(int fieldX, int fieldY, int cellSize) const
{
    const int cx = fieldX + m_pos.x * cellSize + cellSize / 2;
    const int cy = fieldY + m_pos.y * cellSize + cellSize / 2;
    const int radius = cellSize / 2 - 3;

    DrawCircle(cx, cy, radius, GetColor(255, 230, 40), TRUE);

    int eyeX = cx;
    int eyeY = cy;

    switch (m_direction)
    {
    case Direction::Up:
        eyeY -= radius / 3;
        break;
    case Direction::Down:
        eyeY += radius / 3;
        break;
    case Direction::Left:
        eyeX -= radius / 3;
        break;
    case Direction::Right:
        eyeX += radius / 3;
        break;
    }

    DrawCircle(eyeX, eyeY, 2, GetColor(20, 20, 20), TRUE);
}

GridPos Player::GetNextPosition_(Direction dir) const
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

bool Player::CanMove_(Direction dir, const TileMap& map) const
{
    const GridPos next = GetNextPosition_(dir);
    return !map.IsWall(next);
}