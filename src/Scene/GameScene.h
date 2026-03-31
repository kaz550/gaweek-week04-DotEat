#pragma once
#include "IScene.h"
#include "../Game/Player.h"
#include "../Game/Enemy.h"
#include "../Game/TileMap.h"
#include "SceneContext.h"
#include <vector>

class SceneManager;

class GameScene : public IScene
{
public:
    explicit GameScene(SceneManager* mgr);

    void Enter() override;
    void Update(float dt, const class Input& input) override;
    void Draw() override;

private:
    static constexpr int CELL_SIZE = 32;

    static constexpr int MAP_PIXEL_SIZE = TileMap::WIDTH * CELL_SIZE;
    static constexpr int FIELD_X = 24;
    static constexpr int FIELD_Y = 24;

    static constexpr int HUD_X = 760;
    static constexpr int HUD_Y = 40;

    static constexpr float PLAYER_MOVE_INTERVAL = 0.16f;
    static constexpr float ENEMY_MOVE_INTERVAL = 0.18f;
    static constexpr float FRIGHTENED_DURATION = 6.0f;

private:
    void HandleInput_(const class Input& input);
    void UpdatePlayer_(float dt);
    void UpdateEnemies_(float dt);
    void UpdateEnemyState_(float dt);

    void CheckCollision_();
    void OnPlayerMiss_();
    void OnEnemyEaten_(Enemy& enemy);

    void ResetPositions_();
    void StartStage_(int stageNumber);
    void SetupEnemiesForStage_(int stageNumber);

private:
    SceneManager* m_mgr = nullptr;

    TileMap m_tileMap;
    Player m_player;
    std::vector<Enemy> m_enemies;

    int m_score = 0;
    int m_collectedDots = 0;
    int m_lives = 3;
    int m_stageNumber = 1;
    bool m_isGameOver = false;

    float m_playerMoveTimer = 0.0f;
    float m_enemyMoveTimer = 0.0f;
    float m_frightenedTimer = 0.0f;
};