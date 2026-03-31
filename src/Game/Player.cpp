#include "Player.h"
#include "TileMap.h"
#include "DxLib.h"

void Player::Reset(const GridPos& startPos)
{
    m_pos = startPos;
    m_direction = Direction::Left;
}

bool Player::TryMove(Direction dir, const TileMap& map)
{
    const GridPos next = GetNextPosition_(dir);

    if (map.IsWall(next))
    {
        return false;
    }

    m_pos = next;
    m_direction = dir;
    return true;
}

GridPos Player::GetPosition() const
{
    return m_pos;
}

void Player::Draw(int fieldX, int fieldY, int cellSize) const
{
    const int cx = fieldX + m_pos.x * cellSize + cellSize / 2;
    const int cy = fieldY + m_pos.y * cellSize + cellSize / 2;
    const int radius = cellSize / 2 - 3;

    DrawCircle(cx, cy, radius, GetColor(255, 230, 40), TRUE);

    DrawCircle(
        cx + radius / 3,
        cy - radius / 3,
        2,
        GetColor(20, 20, 20),
        TRUE
    );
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