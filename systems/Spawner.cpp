#include "Spawner.hpp"
#include <cstdlib>
#include "../world/Obstacle.hpp"

void Spawner::update(float dt, World& world, const LevelData& level) {
    obstacleTimer += dt;
    keyTimer      += dt;

    // ── Spawn a wave of 2–3 obstacles ───────────────────────
    if (obstacleTimer >= level.obstacleSpawnTime) {
        int count = 2 + rand() % 2;   // 2 or 3 per wave

        float offsetX = 0.f;
        for (int i = 0; i < count; i++) {
            int type = rand() % 3;

            Obstacle::ObstacleType obsType;
            if (type == 0)      obsType = Obstacle::ObstacleType::Normal;
            else if (type == 1) obsType = Obstacle::ObstacleType::Double;
            else                obsType = Obstacle::ObstacleType::Falling;

            world.obstacles.emplace_back(level.obstacleSpeed, obsType, offsetX);

            // Random gap for the NEXT obstacle: 250–400 px
            float gap = 250.f + static_cast<float>(rand() % 151);
            offsetX += gap;
        }

        obstacleTimer = 0.f;
    }

    // ── Spawn keys (only when none are on screen) ────────────
    if (keyTimer >= level.keySpawnTime && world.keys.empty()) {
        world.keys.emplace_back(sf::Vector2f(820.f, 500.f));
        keyTimer = 0.f;
    }
}
