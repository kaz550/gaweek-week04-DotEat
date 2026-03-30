#pragma once
#include "GridPos.h"

class Food
{
public:
    void SetPosition(const GridPos& pos);
    const GridPos& GetPosition() const;
    void Draw(int fieldX, int fieldY, int cellSize, int frameCount) const;

private:
    GridPos m_position{};
};