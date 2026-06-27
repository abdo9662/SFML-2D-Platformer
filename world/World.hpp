#pragma once
#include "Player.hpp"
#include "Obstacle.hpp"
#include "Boss.hpp"
#include "Key.hpp"
#include <vector>

class World {
public:
    Player               player;
    std::vector<Obstacle> obstacles;
    std::vector<Key>      keys;
    Boss                  boss;

    int keysCollected = 0;
    int keysRequired  = 1;
    int currentLevel  = 1;

    void update(float dt);
    void clearInactive();
};
