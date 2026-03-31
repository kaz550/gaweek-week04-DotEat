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
    m_score = 0;
    m_collectedDots = 0;
    m_lives = 3;
    m_stageNumber = 1;
    m_isGameOver = false;

    StartStage_(m_stageNumber);
}

void GameScene::Update(float dt, const Input& input)
{
    if (m_isGameOver)
    {
        
        if (input.Triggered(Action::Decide))
        {
            m_mgr->Context().lastScore = static_cast<float>(m_score);
            m_mgr->Context().resultKind = ResultKind::GameOver;
            m_mgr->RequestChange(SceneType::Result);
        }
        return;
    }

    HandleInput_(input);
    UpdateEnemyState_(dt);
    UpdatePlayer_(dt);
    UpdateEnemies_(dt);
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

    for (const Enemy& enemy : m_enemies)
    {
        enemy.Draw(FIELD_X, FIELD_Y, CELL_SIZE);
    }

    DrawFormatString(HUD_X, HUD_Y, GetColor(255, 255, 255), "SCORE : %d", m_score);
    DrawFormatString(HUD_X, HUD_Y + 40, GetColor(255, 255, 255), "STAGE : %d", m_stageNumber);
    DrawFormatString(HUD_X, HUD_Y + 80, GetColor(255, 255, 255), "LIFE  : %d", m_lives);
    DrawFormatString(HUD_X, HUD_Y + 120, GetColor(255, 255, 255), "ENEMY : %d", static_cast<int>(m_enemies.size()));
    DrawFormatString(HUD_X, HUD_Y + 160, GetColor(255, 255, 255), "LEFT  : %d", m_tileMap.GetRemainingDotCount());

    DrawString(HUD_X, HUD_Y + 220, "Week4 Dot Eat - Complete", GetColor(180, 180, 180));
    DrawString(HUD_X, HUD_Y + 270, "[Move]", GetColor(255, 220, 120));
    DrawString(HUD_X, HUD_Y + 300, "Hold Arrow / WASD", GetColor(220, 220, 220));

    DrawString(HUD_X, HUD_Y + 360, "[Features]", GetColor(255, 220, 120));
    DrawString(HUD_X, HUD_Y + 390, "- Stage Progress", GetColor(220, 220, 220));
    DrawString(HUD_X, HUD_Y + 420, "- More Enemies", GetColor(220, 220, 220));
    DrawString(HUD_X, HUD_Y + 450, "- Chase / Escape AI", GetColor(220, 220, 220));

    if (m_frightenedTimer > 0.0f)
    {
        DrawFormatString(
            HUD_X,
            HUD_Y + 510,
            GetColor(120, 220, 255),
            "FRIGHTENED : %.1f",
            m_frightenedTimer
        );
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

    Enemy::State state = Enemy::State::Normal;
    if (m_frightenedTimer > 0.0f)
    {
        state = Enemy::State::Frightened;
    }

    for (Enemy& enemy : m_enemies)
    {
        enemy.SetState(state);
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
            ++m_stageNumber;
            StartStage_(m_stageNumber);
            break;
        }
    }
}

void GameScene::UpdateEnemies_(float dt)
{
    m_enemyMoveTimer += dt;

    while (m_enemyMoveTimer >= ENEMY_MOVE_INTERVAL)
    {
        m_enemyMoveTimer -= ENEMY_MOVE_INTERVAL;

        for (Enemy& enemy : m_enemies)
        {
            enemy.Step(m_tileMap, m_player.GetPosition());
            CheckCollision_();

            if (m_isGameOver)
            {
                return;
            }
        }
    }
}

void GameScene::CheckCollision_()
{
    for (Enemy& enemy : m_enemies)
    {
        if (m_player.GetPosition() != enemy.GetPosition())
        {
            continue;
        }

        if (enemy.GetState() == Enemy::State::Frightened)
        {
            OnEnemyEaten_(enemy);
        }
        else
        {
            OnPlayerMiss_();
        }

        return;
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

void GameScene::OnEnemyEaten_(Enemy& enemy)
{
    m_score += 200;
    enemy.Reset(enemy.GetStartPosition());

    if (m_frightenedTimer > 0.0f)
    {
        enemy.SetState(Enemy::State::Frightened);
    }
}

void GameScene::ResetPositions_()
{
    m_player.Reset(m_tileMap.GetPlayerStart());

    for (Enemy& enemy : m_enemies)
    {
        enemy.Reset(enemy.GetStartPosition());
    }

    UpdateEnemyState_(0.0f);

    m_playerMoveTimer = 0.0f;
    m_enemyMoveTimer = 0.0f;
}

void GameScene::StartStage_(int stageNumber)
{
    m_tileMap.Load();
    m_player.Reset(m_tileMap.GetPlayerStart());

    SetupEnemiesForStage_(stageNumber);

    m_frightenedTimer = 0.0f;
    m_playerMoveTimer = 0.0f;
    m_enemyMoveTimer = 0.0f;
}

void GameScene::SetupEnemiesForStage_(int stageNumber)
{
    m_enemies.clear();

    const int enemyCount = stageNumber;
    const GridPos enemyStarts[] =
    {
        { 10, 10 },
        { 9, 10 },
        { 11, 10 },
        { 10, 9 },
        { 10, 11 },
        { 9, 9 },
        { 11, 11 },
        { 9, 11 }
    };

    const int maxStarts = static_cast<int>(sizeof(enemyStarts) / sizeof(enemyStarts[0]));
    const int spawnCount = enemyCount < maxStarts ? enemyCount : maxStarts;

    for (int i = 0; i < spawnCount; ++i)
    {
        Enemy enemy;
        enemy.Reset(enemyStarts[i]);
        m_enemies.push_back(enemy);
    }
}