#include "TileMap.h"
#include "DxLib.h"

void TileMap::Load()
{
    LoadFromText_();
}

bool TileMap::IsInside(const GridPos& pos) const
{
    return
        pos.x >= 0 &&
        pos.x < WIDTH &&
        pos.y >= 0 &&
        pos.y < HEIGHT;
}

bool TileMap::IsWall(const GridPos& pos) const
{
    if (!IsInside(pos))
    {
        return true;
    }

    return m_tiles[pos.y][pos.x] == Tile::Wall;
}

bool TileMap::HasDot(const GridPos& pos) const
{
    if (!IsInside(pos))
    {
        return false;
    }

    return m_tiles[pos.y][pos.x] == Tile::Dot;
}

bool TileMap::CollectDot(const GridPos& pos)
{
    if (!HasDot(pos))
    {
        return false;
    }

    m_tiles[pos.y][pos.x] = Tile::Empty;
    --m_remainingDots;
    return true;
}

int TileMap::GetRemainingDotCount() const
{
    return m_remainingDots;
}

GridPos TileMap::GetPlayerStart() const
{
    return m_playerStart;
}

void TileMap::Draw(int fieldX, int fieldY, int cellSize) const
{
    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            const int px = fieldX + x * cellSize;
            const int py = fieldY + y * cellSize;

            if (m_tiles[y][x] == Tile::Wall)
            {
                DrawBox(
                    px,
                    py,
                    px + cellSize,
                    py + cellSize,
                    GetColor(40, 80, 220),
                    TRUE
                );

                DrawBox(
                    px + 2,
                    py + 2,
                    px + cellSize - 2,
                    py + cellSize - 2,
                    GetColor(20, 35, 120),
                    FALSE
                );
            }
            else
            {
                DrawBox(
                    px,
                    py,
                    px + cellSize,
                    py + cellSize,
                    GetColor(15, 15, 25),
                    TRUE
                );

                if (m_tiles[y][x] == Tile::Dot)
                {
                    DrawCircle(
                        px + cellSize / 2,
                        py + cellSize / 2,
                        4,
                        GetColor(255, 220, 120),
                        TRUE
                    );
                }
            }
        }
    }
}

void TileMap::LoadFromText_()
{
    static const char* MAP[HEIGHT] =
    {
        "#####################",
        "#P........#.........#",
        "#.###.###.#.###.###.#",
        "#...................#",
        "#.###.#.#####.#.###.#",
        "#.....#...#...#.....#",
        "#####.###.#.###.#####",
        "#.........#.........#",
        "#.###.###.#.###.###.#",
        "#...#...........#...#",
        "###.#.#.#####.#.#.###",
        "#.....#...#...#.....#",
        "#.###.###.#.###.###.#",
        "#...#...........#...#",
        "#.#.#.#.#####.#.#.#.#",
        "#.#...#...#...#...#.#",
        "#.#####.#.#.#.#####.#",
        "#.......#...#.......#",
        "#.###.#####.#####.#.#",
        "#........#........#.#",
        "#####################"
    };

    m_remainingDots = 0;

    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            const char c = MAP[y][x];

            if (c == '#')
            {
                m_tiles[y][x] = Tile::Wall;
            }
            else if (c == '.')
            {
                m_tiles[y][x] = Tile::Dot;
                ++m_remainingDots;
            }
            else if (c == 'P')
            {
                m_tiles[y][x] = Tile::Empty;
                m_playerStart = { x, y };
            }
            else
            {
                m_tiles[y][x] = Tile::Empty;
            }
        }
    }
}