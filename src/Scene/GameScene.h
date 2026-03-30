#pragma once
#include "IScene.h"
#include "../Game/Snake.h"
#include "../Game/Food.h"
#include "SceneContext.h" // Åö à»å„Ç±ÇÃÉãÅ[ÉãÇ≈ìùàÍ

class SceneManager;
class Camera2D;

class GameScene : public IScene
{
public:
    explicit GameScene(SceneManager* mgr);
    ~GameScene();

    void Enter() override;
    void Update(float dt, const class Input& input) override;
    void Draw() override;

private:
    enum class State
    {
        Playing,
        GameOver
    };

private:
    static constexpr int CELL_SIZE = 32;
    static constexpr int GRID_WIDTH = 30;
    static constexpr int GRID_HEIGHT = 20;

    static constexpr int FIELD_X = 160;
    static constexpr int FIELD_Y = 40;

    static constexpr float START_MOVE_INTERVAL = 0.20f;
    static constexpr float MIN_MOVE_INTERVAL = 0.08f;
    static constexpr float SPEED_STEP = 0.02f;
    static constexpr int SPEED_UP_FOOD_COUNT = 3;

    static constexpr float SCORE_FLASH_DURATION = 0.12f;
    static constexpr float EAT_SHAKE_STRENGTH = 4.0f;
    static constexpr float EAT_SHAKE_TIME = 0.08f;
    static constexpr float GAMEOVER_SHAKE_STRENGTH = 10.0f;
    static constexpr float GAMEOVER_SHAKE_TIME = 0.18f;

private:
    void SpawnFood();
    bool IsInsideField(const GridPos& pos) const;
    void ApplySpeedUp();
    void EnterGameOver();
    void TriggerEatFx_();

private:
    SceneManager* m_mgr = nullptr;
    Camera2D* m_camera = nullptr;

    Snake m_snake;
    Food m_food;

    State m_state = State::Playing;

    int m_score = 0;
    int m_foodEaten = 0;
    int m_frameCount = 0;

    float m_moveTimer = 0.0f;
    float m_moveInterval = START_MOVE_INTERVAL;
    float m_scoreFlashTimer = 0.0f;
};