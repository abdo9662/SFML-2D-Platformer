#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

// ── Projectile ───────────────────────────────────────────────
struct Projectile {
    sf::CircleShape shape;
    sf::Vector2f    velocity;
    bool            active = true;

    Projectile(float x, float y, sf::Vector2f vel) : velocity(vel) {
        shape.setRadius(8.f);
        shape.setFillColor(sf::Color(255, 80, 0));
        shape.setOrigin({8.f, 8.f});
        shape.setPosition({x, y});
    }

    void update(float dt) {
        shape.move(velocity * dt);
        float px = shape.getPosition().x;
        float py = shape.getPosition().y;
        if (px < -20.f || px > 820.f || py < -20.f || py > 620.f)
            active = false;
    }

    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
    void draw(sf::RenderWindow& w) const { w.draw(shape); }
};

// ── Boss ─────────────────────────────────────────────────────
class Boss {
public:
    static constexpr float PHASE_DURATION      = 15.f;
    static constexpr float TRANSITION_DURATION = 2.5f; // seconds frozen between phases

    Boss();

    void update(float dt);
    void reset();

    bool isDead()         const;
    bool isTransitioning() const { return transitioning; }  // Game uses this to draw overlay
    float getTransitionProgress() const;  // 0.0 → 1.0 over the transition window

    int   getPhase()      const { return phase; }
    float getPhaseTimer() const { return phaseTimer; }

    sf::FloatRect getBounds() const;
    std::vector<Projectile>& getProjectiles();

    void draw(sf::RenderWindow& window);

private:
    void shoot();
    void beginTransition();   // freeze + start flicker
    void finishTransition();  // actually enter phase 2
    void drawHealthBar(sf::RenderWindow& window);

    // Visuals
    sf::RectangleShape body;
    sf::RectangleShape eye;
    sf::RectangleShape healthBarBg;
    sf::RectangleShape healthBar;

    // Dark-fantasy textures (loaded once, applied to shapes)
    sf::Texture texPhase1;
    sf::Texture texPhase2;
    sf::Texture texEye;
    sf::Texture texProjectile;

    // Phase state
    int   phase            = 1;
    bool  dead             = false;
    float phaseTimer       = 0.f;

    // Phase-transition animation
    bool  transitioning    = false;
    float transitionTimer  = 0.f;  // counts up to TRANSITION_DURATION

    // Movement
    float moveSpeed  = 120.f;
    float moveDir    = 1.f;

    // Shooting
    float shootTimer    = 0.f;
    float shootInterval = 1.5f;

    std::vector<Projectile> projectiles;
};
