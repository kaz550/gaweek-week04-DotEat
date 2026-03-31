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
    m_lives = 3;
    m_isClear = false;
    m_isGameOver = false;

    m_playerMoveTimer = 0.0f;
    m_enemyMoveTimer = 0.0f;
    m_frightenedTimer = 0.0f;
}

void GameScene::Update(float dt, const Input& input)
{
    if (m_isClear || m_isGameOver)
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
    DrawFormatString(HUD_X, HUD_Y + 120, GetColor(255, 255, 255), "LIFE  : %d", m_lives);

    DrawString(HUD_X, HUD_Y + 180, "Week4 Dot Eat - Day6", GetColor(180, 180, 180));
    DrawString(HUD_X, HUD_Y + 230, "[Move]", GetColor(255, 220, 120));
    DrawString(HUD_X, HUD_Y + 260, "Hold Arrow / WASD", GetColor(220, 220, 220));

    DrawString(HUD_X, HUD_Y + 320, "[Today]", GetColor(255, 220, 120));
    DrawString(HUD_X, HUD_Y + 350, "- Collision", GetColor(220, 220, 220));
    DrawString(HUD_X, HUD_Y + 380, "- Miss / Retry", GetColor(220, 220, 220));
    DrawString(HUD_X, HUD_Y + 410, "- Eat Enemy", GetColor(220, 220, 220));

    if (m_frightenedTimer > 0.0f)
    {
        DrawFormatString(
            HUD_X,
            HUD_Y + 470,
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

    if (m_isGameOver)
    {
        DrawBox(300, 300, 980, 380, GetColor(0, 0, 0), TRUE);
        DrawString(560, 325, "GAME OVER", GetColor(255, 100, 100));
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

        CheckCollision_();
        if (m_isGameOver)
        {
            break;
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

        CheckCollision_();
        if (m_isGameOver)
        {
            break;
        }
    }
}

void GameScene::CheckCollision_()
{
    if (m_player.GetPosition() != m_enemy.GetPosition())
    {
        return;
    }

    if (m_enemy.GetState() == Enemy::State::Frightened)
    {
        OnEnemyEaten_();
    }
    else
    {
        OnPlayerMiss_();
    }
}

void GameScene::OnPlayerMiss_()
{
    --m_lives;

    if (m_lives <= 0)
    {
        m_lives = 0;
        m_isGameOver = true;
        return;
    }

    m_frightenedTimer = 0.0f;
    ResetPositions_();
}

void GameScene::OnEnemyEaten_()
{
    m_score += 200;
    m_enemy.Reset(m_enemy.GetStartPosition());

    if (m_frightenedTimer > 0.0f)
    {
        m_enemy.SetState(Enemy::State::Frightened);
    }
}

void GameScene::ResetPositions_()
{
    m_player.Reset(m_tileMap.GetPlayerStart());
    m_enemy.Reset(m_enemy.GetStartPosition());

    m_playerMoveTimer = 0.0f;
    m_enemyMoveTimer = 0.0f;
}