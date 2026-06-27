#include "ParallaxBackground.hpp"
#include <iostream>

void ParallaxBackground::load(const std::string& bg,
                               const std::string& mid,
                               const std::string& fg)
{
    loaded = false;

    if (!bgTex.loadFromFile(bg))
        std::cout << "ParallaxBackground: failed to load: " << bg << "\n";
    if (!midTex.loadFromFile(mid))
        std::cout << "ParallaxBackground: failed to load: " << mid << "\n";
    if (!fgTex.loadFromFile(fg))
        std::cout << "ParallaxBackground: failed to load: " << fg << "\n";

    // Guard: if any texture has zero size the scroll-wrap math would
    // divide by zero — skip sprite creation so update/draw are no-ops.
    if (bgTex.getSize().x  == 0 ||
        midTex.getSize().x == 0 ||
        fgTex.getSize().x  == 0)
    {
        std::cout << "ParallaxBackground: one or more textures failed; background disabled.\n";
        return;
    }

    bg1  = std::make_unique<sf::Sprite>(bgTex);
    bg2  = std::make_unique<sf::Sprite>(bgTex);
    mid1 = std::make_unique<sf::Sprite>(midTex);
    mid2 = std::make_unique<sf::Sprite>(midTex);
    fg1  = std::make_unique<sf::Sprite>(fgTex);
    fg2  = std::make_unique<sf::Sprite>(fgTex);

    bg2 ->setPosition({static_cast<float>(bgTex .getSize().x), 0.f});
    mid2->setPosition({static_cast<float>(midTex.getSize().x), 0.f});
    fg2 ->setPosition({static_cast<float>(fgTex .getSize().x), 0.f});

    loaded = true;
}

void ParallaxBackground::update(float dt) {
    if (!loaded) return;

    auto movePair = [&](auto& a, auto& b, float speed) {
        a->move({-speed * dt, 0.f});
        b->move({-speed * dt, 0.f});
    };

    movePair(bg1,  bg2,  20.f);
    movePair(mid1, mid2, 40.f);
    movePair(fg1,  fg2,  80.f);

    auto wrapPair = [](auto& a, auto& b, float width) {
        if (a->getPosition().x <= -width)
            a->setPosition({b->getPosition().x + width, 0.f});
        if (b->getPosition().x <= -width)
            b->setPosition({a->getPosition().x + width, 0.f});
    };

    wrapPair(bg1,  bg2,  static_cast<float>(bgTex .getSize().x));
    wrapPair(mid1, mid2, static_cast<float>(midTex.getSize().x));
    wrapPair(fg1,  fg2,  static_cast<float>(fgTex .getSize().x));
}

void ParallaxBackground::draw(sf::RenderWindow& window) {
    if (!loaded) return;

    window.draw(*bg1);  window.draw(*bg2);
    window.draw(*mid1); window.draw(*mid2);
    window.draw(*fg1);  window.draw(*fg2);
}
