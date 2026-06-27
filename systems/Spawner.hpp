#pragma once
#include "../world/World.hpp"
#include "../gameplay/LevelSystem.hpp"

class Spawner {
public:
    void update(float dt, World& world, const LevelData& level); // 🔥 UPDATED
    void reset() {
        obstacleTimer = 0.f;
        keyTimer = 0.f;
    }
    
private:
    float obstacleTimer = 0.f;
    float keyTimer = 0.f;
};