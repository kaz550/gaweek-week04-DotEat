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
    m_enemy.Reset({ 10, 10 });

    m_score = 0;
    m_collectedDots = 0;
    m_isClear = false;

    m_playerMoveTimer = 0.0f;
    m_enemyMoveTimer = 0.0f;
    m_frightenedTimer = 0.0f;
}

void GameScene::Update(float dt, const Input& input)
{
    if (m_isClear)
    {
        return;
    }

    HandleInput_(input);
    UpdateEnemyState_(dt);
    UpdatePlayer_(dt);
    UpdateEnemy_(dt);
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
    m_enemy.Draw(FIELD_X, FIELD_Y, CELL_SIZE);

    DrawFormatString(HUD_X, HUD_Y, GetColor(255, 255, 255), "SCORE : %d", m_score);
    DrawFormatString(HUD_X, HUD_Y + 40, GetColor(255, 255, 255), "DOT   : %d", m_collectedDots);
    DrawFormatString(HUD_X, HUD_Y + 80, GetColor(255, 255, 255), "LEFT  : %d", m_tileMap.GetRemainingDotCount());

    DrawString(HUD_X, HUD_Y + 140, "Week4 Dot Eat - Day5", GetColor(180, 180, 180));
    DrawString(HUD_X, HUD_Y + 190, "[Move]", GetColor(255, 220, 120));
    DrawString(HUD_X, HUD_Y + 220, "Hold Arrow / WASD", GetColor(220, 220, 220));

    DrawString(HUD_X, HUD_Y + 280, "[Today]", GetColor(255, 220, 120));
    DrawString(HUD_X, HUD_Y + 310, "- Power Food", GetColor(220, 220, 220));
    DrawString(HUD_X, HUD_Y + 340, "- Frightened State", GetColor(220, 220, 220));
    DrawString(HUD_X, HUD_Y + 370, "- Run Away AI", GetColor(220, 220, 220));

    if (m_frightenedTimer > 0.0f)
    {
        DrawFormatString(
            HUD_X,
            HUD_Y + 430,
            GetColor(120, 220, 255),
            "FRIGHTENED : %.1f",
            m_frightenedTimer
        );
    }

    if (m_isClear)
    {
        DrawBox(300, 300, 980, 380, GetColor(0, 0, 0), TRUE);
        DrawString(520, 325, "ALL DOTS CLEAR!", GetColor(255, 240, 120));
    }
}

void GameScene::HandleInput_(const Input& input)
{
    if (input.Pressed(Action::Up))
    {
        m_player.SetDesiredDirection(Player::Direction::Up);
    }
    else if (input.Pressed(Action::Down))
    {
        m_player.SetDesiredDirection(Player::Direction::Down);
    }
    else if (input.Pressed(Action::Left))
    {
        m_player.SetDesiredDirection(Player::Direction::Left);
    }
    else if (input.Pressed(Action::Right))
    {
        m_player.SetDesiredDirection(Player::Direction::Right);
    }
}

void GameScene::UpdateEnemyState_(float dt)
{
    if (m_frightenedTimer > 0.0f)
    {
        m_frightenedTimer -= dt;
        if (m_frightenedTimer < 0.0f)
        {
            m_frightenedTimer = 0.0f;
        }
    }

    if (m_frightenedTimer > 0.0f)
    {
        m_enemy.SetState(Enemy::State::Frightened);
    }
    else
    {
        m_enemy.SetState(Enemy::State::Normal);
    }
}

void GameScene::UpdatePlayer_(float dt)
{
    m_playerMoveTimer += dt;

    while (m_playerMoveTimer >= PLAYER_MOVE_INTERVAL)
    {
        m_playerMoveTimer -= PLAYER_MOVE_INTERVAL;

        const bool moved = m_player.Step(m_tileMap);
        if (!moved)
        {
            continue;
        }

        const TileMap::CollectResult result = m_tileMap.CollectItem(m_player.GetPosition());

        if (result == TileMap::CollectResult::Dot)
        {
            m_score += 10;
            ++m_collectedDots;
        }
        else if (result == TileMap::CollectResult::PowerFood)
        {
            m_score += 50;
            ++m_collectedDots;
            m_frightenedTimer = FRIGHTENED_DURATION;
        }

        if (m_tileMap.GetRemainingDotCount() <= 0)
        {
            m_isClear = true;
            break;
        }
    }
}

void GameScene::UpdateEnemy_(float dt)
{
    m_enemyMoveTimer += dt;

    while (m_enemyMoveTimer >= ENEMY_MOVE_INTERVAL)
    {
        m_enemyMoveTimer -= ENEMY_MOVE_INTERVAL;
        m_enemy.Step(m_tileMap, m_player.GetPosition());
    }
}