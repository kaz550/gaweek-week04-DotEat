#include "Snake.h"
#include "DxLib.h"

void Snake::Reset(const GridPos& startPos)
{
    m_segments.clear();

    m_segments.push_back(startPos);
    m_segments.push_back({ startPos.x - 1, startPos.y });
    m_segments.push_back({ startPos.x - 2, startPos.y });

    m_direction = Direction::Right;
    m_nextDirection = Direction::Right;
    m_growPending = false;
}

void Snake::UpdateDirection(Direction dir)
{
    if (IsOpposite(m_direction, dir))
    {
        return;
    }

    m_nextDirection = dir;
}

void Snake::Move()
{
    m_direction = m_nextDirection;

    GridPos nextHead = GetNextHeadPosition();
    m_segments.insert(m_segments.begin(), nextHead);

    if (!m_growPending)
    {
        m_segments.pop_back();
    }
    else
    {
        m_growPending = false;
    }
}

void Snake::Grow()
{
    m_growPending = true;
}

void Snake::Draw(int fieldX, int fieldY, int cellSize) const
{
    for (size_t i = 0; i < m_segments.size(); ++i)
    {
        const int x = fieldX + m_segments[i].x * cellSize;
        const int y = fieldY + m_segments[i].y * cellSize;

        if (i == 0)
        {
            DrawBox(x, y, x + cellSize, y + cellSize, GetColor(0, 255, 0), TRUE);
        }
        else
        {
            const int inset = 4;
            DrawBox(
                x + inset,
                y + inset,
                x + cellSize - inset,
                y + cellSize - inset,
                GetColor(0, 180, 0),
                TRUE
            );
        }
    }
}

const GridPos& Snake::GetHead() const
{
    return m_segments.front();
}

int Snake::GetLength() const
{
    return static_cast<int>(m_segments.size());
}

bool Snake::Occupies(const GridPos& pos) const
{
    for (const auto& seg : m_segments)
    {
        if (seg == pos)
        {
            return true;
        }
    }

    return false;
}

bool Snake::CheckSelfCollision() const
{
    const GridPos& head = m_segments.front();

    for (size_t i = 1; i < m_segments.size(); ++i)
    {
        if (m_segments[i] == head)
        {
            return true;
        }
    }

    return false;
}

GridPos Snake::GetNextHeadPosition() const
{
    GridPos next = m_segments.front();

    switch (m_direction)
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

bool Snake::IsOpposite(Direction a, Direction b) const
{
    return
        (a == Direction::Up && b == Direction::Down) ||
        (a == Direction::Down && b == Direction::Up) ||
        (a == Direction::Left && b == Direction::Right) ||
        (a == Direction::Right && b == Direction::Left);
}