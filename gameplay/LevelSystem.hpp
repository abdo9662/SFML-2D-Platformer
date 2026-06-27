#pragma once

struct LevelData {
    int levelNumber;
    int keysRequired;
    float obstacleSpeed;
    float obstacleSpawnTime;
    float keySpawnTime;
};

class LevelSystem {
public:
    void loadLevel(int level);
    const LevelData& getCurrentLevel() const;

private:
    LevelData currentLevel;
};