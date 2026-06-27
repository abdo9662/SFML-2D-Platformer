#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

class Key {
public:
    Key(sf::Vector2f position);

    void update(float dt);
    void draw(sf::RenderWindow& window);

    sf::FloatRect getBounds() const;

    bool isActive() const;
    void deactivate();

private:
    sf::CircleShape shape;
    // Stored on the heap so the texture address stays stable
    // when the keys vector reallocates.
    std::unique_ptr<sf::Texture> tex;
    bool active = true;
};
