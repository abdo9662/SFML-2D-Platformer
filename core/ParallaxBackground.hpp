#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>

class ParallaxBackground {
public:
    ParallaxBackground() = default;

    void load(const std::string& bg, const std::string& mid, const std::string& fg);
    void update(float dt);
    void draw(sf::RenderWindow& window);

private:
    sf::Texture bgTex, midTex, fgTex;
    bool loaded = false;

    std::unique_ptr<sf::Sprite> bg1,  bg2;
    std::unique_ptr<sf::Sprite> mid1, mid2;
    std::unique_ptr<sf::Sprite> fg1,  fg2;
};
