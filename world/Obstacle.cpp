#include "Obstacle.hpp"
#include <iostream>

Obstacle::Obstacle(float speed, ObstacleType type, float offsetX)
    : speed(speed), type(type),
      tex(std::make_unique<sf::Texture>())
{
    const float spawnX  = 820.f + offsetX;
    const float groundY = 500.f;

    switch (type) {
        case ObstacleType::Normal:
            shape.setSize({40.f, 40.f});
            shape.setPosition({spawnX, groundY});
            if (tex->loadFromFile("assets/obstacle_normal.png")) {
                shape.setTexture(tex.get());
                shape.setFillColor(sf::Color::White);
            } else {
                shape.setFillColor(sf::Color::Yellow);
            }
            break;

        case ObstacleType::Double:
            shape.setSize({40.f, 80.f});
            shape.setPosition({spawnX, groundY - 40.f});
            if (tex->loadFromFile("assets/obstacle_double.png")) {
                shape.setTexture(tex.get());
                shape.setFillColor(sf::Color::White);
            } else {
                shape.setFillColor(sf::Color::Red);
            }
            break;

        case ObstacleType::Falling:
            shape.setSize({40.f, 40.f});
            shape.setPosition({spawnX, -50.f});
            if (tex->loadFromFile("assets/obstacle_falling.png")) {
                shape.setTexture(tex.get());
                shape.setFillColor(sf::Color::White);
            } else {
                shape.setFillColor(sf::Color::Magenta);
            }
            break;
    }
}

void Obstacle::update(float dt) {
    shape.move({-speed * dt, 0.f});

    if (type == ObstacleType::Falling) {
        const float fallSpeed = 300.f;
        shape.move({0.f, fallSpeed * dt});
    }

    const float x = shape.getPosition().x;
    const float y = shape.getPosition().y;
    if (x < -50.f || y > 650.f)
        active = false;
}

void Obstacle::draw(sf::RenderWindow& window) {
    window.draw(shape);
}

sf::FloatRect Obstacle::getBounds() const {
    return shape.getGlobalBounds();
}

bool Obstacle::isActive() const { return active; }
void Obstacle::deactivate()     { active = false; }
