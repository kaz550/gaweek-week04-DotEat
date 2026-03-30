#include "Food.h"
#include "DxLib.h"

void Food::SetPosition(const GridPos& pos)
{
    m_position = pos;
}

const GridPos& Food::GetPosition() const
{
    return m_position;
}

void Food::Draw(int fieldX, int fieldY, int cellSize, int frameCount) const
{
    const int x = fieldX + m_position.x * cellSize;
    const int y = fieldY + m_position.y * cellSize;

    const bool bright = ((frameCount / 15) % 2) == 0;
    const int color = bright ? GetColor(255, 80, 80) : GetColor(220, 40, 40);

    DrawBox(x + 4, y + 4, x + cellSize - 4, y + cellSize - 4, color, TRUE);
}