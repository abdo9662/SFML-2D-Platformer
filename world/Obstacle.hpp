#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

class Obstacle {
public:
    enum class ObstacleType {
        Normal,
        Double,
        Falling
    };

    // offsetX staggers each obstacle in a wave further right off-screen
    Obstacle(float speed, ObstacleType type, float offsetX = 0.f);

    void update(float dt);
    void draw(sf::RenderWindow& window);

    sf::FloatRect getBounds() const;

    bool isActive() const;
    void deactivate();

private:
    sf::RectangleShape shape;
    // Stored on the heap so the texture address stays stable
    // when the obstacles vector reallocates.
    std::unique_ptr<sf::Texture> tex;
    float speed;
    bool active = true;

    ObstacleType type;
};
