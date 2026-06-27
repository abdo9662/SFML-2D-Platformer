#include "LevelSystem.hpp"

void LevelSystem::loadLevel(int level) {
    currentLevel.levelNumber = level;

    switch (level) {
        case 1:
            currentLevel.keysRequired      = 1;
            currentLevel.obstacleSpeed     = 7.f * 50.f;
            currentLevel.obstacleSpawnTime = 2.0f;
            currentLevel.keySpawnTime      = 7.0f;
            break;

        case 2:
            currentLevel.keysRequired      = 1;
            currentLevel.obstacleSpeed     = 8.f * 50.f;
            currentLevel.obstacleSpawnTime = 1.8f;
            currentLevel.keySpawnTime      = 8.0f;
            break;

        case 3:
            currentLevel.keysRequired      = 1;
            currentLevel.obstacleSpeed     = 9.f * 50.f;
            currentLevel.obstacleSpawnTime = 1.5f;
            currentLevel.keySpawnTime      = 9.0f;
            break;

        case 4:
            currentLevel.keysRequired      = 1;
            currentLevel.obstacleSpeed     = 10.f * 50.f;
            currentLevel.obstacleSpawnTime = 1.2f;
            currentLevel.keySpawnTime      = 10.0f;
            break;

        case 5:
            // Level 5 is the boss level; the spawner is skipped entirely
            // in Game::update, so these values are never read. They are
            // set to safe defaults to avoid uninitialised data.
            currentLevel.keysRequired      = 0;
            currentLevel.obstacleSpeed     = 0.f;
            currentLevel.obstacleSpawnTime = 0.f;
            currentLevel.keySpawnTime      = 0.f;
            break;

        default:
            loadLevel(1);
            break;
    }
}

const LevelData& LevelSystem::getCurrentLevel() const {
    return currentLevel;
}
