#include "Key.hpp"
#include <iostream>

Key::Key(sf::Vector2f position)
    : tex(std::make_unique<sf::Texture>())
{
    shape.setRadius(10.f);
    shape.setOrigin({10.f, 10.f});
    shape.setPosition(position);

    if (tex->loadFromFile("assets/key.png")) {
        shape.setTexture(tex.get());
        shape.setFillColor(sf::Color::White);
    } else {
        std::cout << "Key: could not load key.png, using fallback\n";
        shape.setFillColor(sf::Color::Cyan);
    }
}

void Key::update(float dt) {
    shape.move({-200.f * dt, 0.f});
    if (shape.getPosition().x < -50.f)
        active = false;
}

void Key::draw(sf::RenderWindow& window) {
    window.draw(shape);
}

sf::FloatRect Key::getBounds() const {
    return shape.getGlobalBounds();
}

bool Key::isActive() const  { return active; }
void Key::deactivate()      { active = false; }
