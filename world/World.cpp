#include "World.hpp"
#include <algorithm>

void World::update(float dt) {
    player.update(dt);

    for (auto& obstacle : obstacles)
        obstacle.update(dt);

    for (auto& key : keys)
        key.update(dt);

    // Boss is only active on level 5
    if (currentLevel == 5)
        boss.update(dt);
}

void World::clearInactive() {
    auto removeIf = [](auto& vec, auto pred) {
        vec.erase(std::remove_if(vec.begin(), vec.end(), pred), vec.end());
    };

    removeIf(obstacles, [](const Obstacle& o) { return !o.isActive(); });
    removeIf(keys,      [](const Key& k)      { return !k.isActive(); });
}
