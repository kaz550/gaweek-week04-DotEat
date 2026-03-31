#include "GameScene.h"
#include "SceneManager.h"

#include "../Input/Input.h"
#include "DxLib.h"

GameScene::GameScene(SceneManager* mgr)
    : m_mgr(mgr)
{
}

void GameScene::Enter()
{
    m_tileMap.Load();
    m_player.Reset(m_tileMap.GetPlayerStart());

    m_score = 0;
    m_collectedDots = 0;
    m_isClear = false;
}

void GameScene::Update(float dt, const Input& input)
{
    (void)dt;

    if (m_isClear)
    {
        return;
    }

    bool moved = false;

    if (input.Triggered(Action::Up))
    {
        moved = m_player.TryMove(Player::Direction::Up, m_tileMap);
    }
    else if (input.Triggered(Action::Down))
    {
        moved = m_player.TryMove(Player::Direction::Down, m_tileMap);
    }
    else if (input.Triggered(Action::Left))
    {
        moved = m_player.TryMove(Player::Direction::Left, m_tileMap);
    }
    else if (input.Triggered(Action::Right))
    {
        moved = m_player.TryMove(Player::Direction::Right, m_tileMap);
    }

    if (moved)
    {
        if (m_tileMap.CollectDot(m_player.GetPosition()))
        {
            m_score += 10;
            ++m_collectedDots;

            if (m_tileMap.GetRemainingDotCount() <= 0)
            {
                m_isClear = true;
            }
        }
    }
}

void GameScene::Draw()
{
    DrawBox(0, 0, 1280, 720, GetColor(5, 5, 12), TRUE);

    DrawBox(
        FIELD_X - 8,
        FIELD_Y - 8,
        FIELD_X + MAP_PIXEL_SIZE + 8,
        FIELD_Y + MAP_PIXEL_SIZE + 8,
        GetColor(30, 30, 50),
        TRUE
    );

    m_tileMap.Draw(FIELD_X, FIELD_Y, CELL_SIZE);
    m_player.Draw(FIELD_X, FIELD_Y, CELL_SIZE);

    DrawFormatString(HUD_X, HUD_Y, GetColor(255, 255, 255), "SCORE : %d", m_score);
    DrawFormatString(HUD_X, HUD_Y + 40, GetColor(255, 255, 255), "DOT   : %d", m_collectedDots);
    DrawFormatString(HUD_X, HUD_Y + 80, GetColor(255, 255, 255), "LEFT  : %d", m_tileMap.GetRemainingDotCount());

    DrawString(HUD_X, HUD_Y + 140, "Week4 Dot Eat - Day1", GetColor(180, 180, 180));
    DrawString(HUD_X, HUD_Y + 190, "[Move]", GetColor(255, 220, 120));
    DrawString(HUD_X, HUD_Y + 220, "Arrow / WASD", GetColor(220, 220, 220));

    DrawString(HUD_X, HUD_Y + 280, "[Today]", GetColor(255, 220, 120));
    DrawString(HUD_X, HUD_Y + 310, "- TileMap", GetColor(220, 220, 220));
    DrawString(HUD_X, HUD_Y + 340, "- Grid Move", GetColor(220, 220, 220));
    DrawString(HUD_X, HUD_Y + 370, "- Dot Collect", GetColor(220, 220, 220));

    if (m_isClear)
    {
        DrawBox(300, 300, 980, 380, GetColor(0, 0, 0), TRUE);
        DrawString(520, 325, "ALL DOTS CLEAR!", GetColor(255, 240, 120));
    }
}