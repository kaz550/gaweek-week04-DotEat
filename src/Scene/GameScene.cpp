#include "GameScene.h"
#include "SceneManager.h"
#include "SceneType.h"

#include "../Input/Input.h"
#include "../Audio/Audio.h"
#include "../Render/Camera2D.h"

#include "DxLib.h"

GameScene::GameScene(SceneManager* mgr)
    : m_mgr(mgr)
{
    m_camera = new Camera2D();
    m_camera->Reset();
}

GameScene::~GameScene()
{
    delete m_camera;
}

void GameScene::Enter()
{
    m_state = State::Playing;
    m_score = 0;
    m_foodEaten = 0;
    m_frameCount = 0;

    m_moveTimer = 0.0f;
    m_moveInterval = START_MOVE_INTERVAL;
    m_scoreFlashTimer = 0.0f;

    GridPos start{ GRID_WIDTH / 2, GRID_HEIGHT / 2 };
    m_snake.Reset(start);
    SpawnFood();

    m_camera->Reset();
    Audio::Instance().PlayBgm(true);
}

void GameScene::Update(float dt, const Input& input)
{
    ++m_frameCount;

    m_camera->Update(dt);

    if (m_scoreFlashTimer > 0.0f)
    {
        m_scoreFlashTimer -= dt;
        if (m_scoreFlashTimer < 0.0f)
        {
            m_scoreFlashTimer = 0.0f;
        }
    }

    if (m_state == State::GameOver)
    {
        if (input.Triggered(Action::Decide))
        {
            m_mgr->Context().lastScore = static_cast<float>(m_score);
            m_mgr->Context().resultKind = ResultKind::GameOver;
            Audio::Instance().PlaySe("decide");
            m_mgr->RequestChange(SceneType::Result);
        }
        return;
    }

    if (input.Triggered(Action::Up))
    {
        m_snake.UpdateDirection(Snake::Direction::Up);
    }
    else if (input.Triggered(Action::Down))
    {
        m_snake.UpdateDirection(Snake::Direction::Down);
    }
    else if (input.Triggered(Action::Left))
    {
        m_snake.UpdateDirection(Snake::Direction::Left);
    }
    else if (input.Triggered(Action::Right))
    {
        m_snake.UpdateDirection(Snake::Direction::Right);
    }

    m_moveTimer += dt;
    if (m_moveTimer >= m_moveInterval)
    {
        m_snake.Move();
        m_moveTimer -= m_moveInterval;

        if (!IsInsideField(m_snake.GetHead()))
        {
            EnterGameOver();
            return;
        }

        if (m_snake.CheckSelfCollision())
        {
            EnterGameOver();
            return;
        }

        if (m_snake.GetHead() == m_food.GetPosition())
        {
            m_snake.Grow();
            m_score += 10;
            ++m_foodEaten;
            ApplySpeedUp();
            SpawnFood();
            TriggerEatFx_();
        }
    }
}

void GameScene::Draw()
{
    const int ox = m_camera->OffsetX();
    const int oy = m_camera->OffsetY();

    DrawBox(0, 0, 1280, 720, GetColor(10, 12, 18), TRUE);

    DrawBox(
        FIELD_X + ox,
        FIELD_Y + oy,
        FIELD_X + ox + GRID_WIDTH * CELL_SIZE,
        FIELD_Y + oy + GRID_HEIGHT * CELL_SIZE,
        GetColor(30, 30, 30),
        TRUE
    );

    for (int x = 0; x <= GRID_WIDTH; ++x)
    {
        const int px = FIELD_X + ox + x * CELL_SIZE;
        DrawLine(
            px,
            FIELD_Y + oy,
            px,
            FIELD_Y + oy + GRID_HEIGHT * CELL_SIZE,
            GetColor(50, 50, 50)
        );
    }

    for (int y = 0; y <= GRID_HEIGHT; ++y)
    {
        const int py = FIELD_Y + oy + y * CELL_SIZE;
        DrawLine(
            FIELD_X + ox,
            py,
            FIELD_X + ox + GRID_WIDTH * CELL_SIZE,
            py,
            GetColor(50, 50, 50)
        );
    }

    m_food.Draw(FIELD_X + ox, FIELD_Y + oy, CELL_SIZE, m_frameCount);
    m_snake.Draw(FIELD_X + ox, FIELD_Y + oy, CELL_SIZE);

    int scoreColor = GetColor(255, 255, 255);
    if (m_scoreFlashTimer > 0.0f)
    {
        scoreColor = GetColor(255, 240, 120);
    }

    DrawFormatString(40, 28, scoreColor, "SCORE : %d", m_score);
    DrawFormatString(40, 58, GetColor(255, 255, 255), "LENGTH: %d", m_snake.GetLength());
    DrawFormatString(40, 88, GetColor(200, 200, 200), "SPEED : %.2f", m_moveInterval);
    DrawString(40, 118, "Week3 Snake - Day7", GetColor(180, 180, 180));

    if (m_state == State::GameOver)
    {
        DrawString(520, 300, "GAME OVER", GetColor(255, 80, 80));
        DrawString(470, 340, "PRESS ENTER TO RESULT", GetColor(255, 255, 255));
    }
}

void GameScene::SpawnFood()
{
    while (true)
    {
        GridPos pos;
        pos.x = GetRand(GRID_WIDTH - 1);
        pos.y = GetRand(GRID_HEIGHT - 1);

        if (!m_snake.Occupies(pos))
        {
            m_food.SetPosition(pos);
            break;
        }
    }
}

bool GameScene::IsInsideField(const GridPos& pos) const
{
    return
        pos.x >= 0 &&
        pos.x < GRID_WIDTH &&
        pos.y >= 0 &&
        pos.y < GRID_HEIGHT;
}

void GameScene::ApplySpeedUp()
{
    if ((m_foodEaten % SPEED_UP_FOOD_COUNT) == 0)
    {
        m_moveInterval -= SPEED_STEP;
        if (m_moveInterval < MIN_MOVE_INTERVAL)
        {
            m_moveInterval = MIN_MOVE_INTERVAL;
        }
    }
}

void GameScene::EnterGameOver()
{
    m_state = State::GameOver;
    m_camera->AddShake(GAMEOVER_SHAKE_STRENGTH, GAMEOVER_SHAKE_TIME);
    Audio::Instance().PlaySe("gameover");
}

void GameScene::TriggerEatFx_()
{
    m_scoreFlashTimer = SCORE_FLASH_DURATION;
    m_camera->AddShake(EAT_SHAKE_STRENGTH, EAT_SHAKE_TIME);
    Audio::Instance().PlaySe("eat");
}