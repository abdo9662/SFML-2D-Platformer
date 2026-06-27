#include "Boss.hpp"
#include <cmath>
#include <algorithm>
#include <iostream>

// ── Constructor ──────────────────────────────────────────────
Boss::Boss() {
    body.setSize({80.f, 80.f});
    body.setFillColor(sf::Color(180, 20, 20));
    body.setOutlineThickness(3.f);
    body.setOutlineColor(sf::Color(255, 60, 60));
    body.setPosition({680.f, 260.f});

    eye.setSize({20.f, 20.f});
    eye.setFillColor(sf::Color::Yellow);

    healthBarBg.setSize({300.f, 20.f});
    healthBarBg.setFillColor(sf::Color(60, 60, 60));
    healthBarBg.setPosition({250.f, 15.f});

    healthBar.setSize({300.f, 20.f});
    healthBar.setFillColor(sf::Color(220, 30, 30));
    healthBar.setPosition({250.f, 15.f});

    // ── Load dark-fantasy textures ────────────────────────────
    if (texPhase1.loadFromFile("assets/boss/body_phase1.png")) {
        body.setTexture(&texPhase1);
        body.setFillColor(sf::Color::White);
        body.setOutlineThickness(0.f);
    } else {
        std::cout << "Boss: could not load body_phase1.png, using fallback colour\n";
    }
    if (!texPhase2.loadFromFile("assets/boss/body_phase2.png"))
        std::cout << "Boss: could not load body_phase2.png\n";
    if (texEye.loadFromFile("assets/boss/eye.png")) {
        eye.setTexture(&texEye);
        eye.setFillColor(sf::Color::White);
    } else {
        std::cout << "Boss: could not load eye.png\n";
    }
    if (!texProjectile.loadFromFile("assets/boss/projectile.png"))
        std::cout << "Boss: could not load projectile.png\n";
}

// ── reset ────────────────────────────────────────────────────
void Boss::reset() {
    phase           = 1;
    dead            = false;
    phaseTimer      = 0.f;
    shootTimer      = 0.f;
    moveSpeed       = 120.f;
    moveDir         = 1.f;
    shootInterval   = 1.5f;
    transitioning   = false;
    transitionTimer = 0.f;

    projectiles.clear();
    body.setPosition({680.f, 260.f});

    if (texPhase1.getSize().x > 0) {
        body.setTexture(&texPhase1);
        body.setFillColor(sf::Color::White);
        body.setOutlineThickness(0.f);
    } else {
        body.setFillColor(sf::Color(180, 20, 20));
        body.setOutlineColor(sf::Color(255, 60, 60));
    }
    healthBar.setSize({300.f, 20.f});
    healthBar.setFillColor(sf::Color(220, 30, 30));
}

// ── beginTransition ──────────────────────────────────────────
void Boss::beginTransition() {
    transitioning   = true;
    transitionTimer = 0.f;
    projectiles.clear();
    shootTimer = 0.f;
}

// ── finishTransition ─────────────────────────────────────────
void Boss::finishTransition() {
    transitioning  = false;
    phase          = 2;
    phaseTimer     = 0.f;
    moveSpeed      = 220.f;
    shootInterval  = 0.7f;

    if (texPhase2.getSize().x > 0) {
        body.setTexture(&texPhase2);
        body.setFillColor(sf::Color::White);
        body.setOutlineThickness(0.f);
    } else {
        body.setFillColor(sf::Color(220, 10, 10));
        body.setOutlineColor(sf::Color(255, 200, 0));
    }
    eye.setFillColor(texEye.getSize().x > 0 ? sf::Color::White : sf::Color::Red);
}

// ── update ───────────────────────────────────────────────────
void Boss::update(float dt) {
    if (dead) return;

    // ── TRANSITION ANIMATION ─────────────────────────────────
    if (transitioning) {
        transitionTimer += dt;
        bool flash = static_cast<int>(transitionTimer / 0.15f) % 2 == 0;
        if (texPhase1.getSize().x > 0)
            body.setFillColor(flash ? sf::Color(255, 220, 80) : sf::Color::White);
        else
            body.setFillColor(flash ? sf::Color(255, 200, 0) : sf::Color(180, 20, 20));

        if (transitionTimer >= TRANSITION_DURATION)
            finishTransition();
        return;
    }

    // ── Phase timer ──────────────────────────────────────────
    phaseTimer += dt;
    if (phase == 1 && phaseTimer >= PHASE_DURATION) { beginTransition(); return; }
    if (phase == 2 && phaseTimer >= PHASE_DURATION) { dead = true; return; }

    // ── Patrol movement ──────────────────────────────────────
    body.move({0.f, moveDir * moveSpeed * dt});
    float posY = body.getPosition().y;
    if (posY < 60.f)  { body.setPosition({body.getPosition().x, 60.f});  moveDir =  1.f; }
    if (posY > 460.f) { body.setPosition({body.getPosition().x, 460.f}); moveDir = -1.f; }

    eye.setPosition({body.getPosition().x + 30.f, body.getPosition().y + 30.f});

    // ── Shooting ─────────────────────────────────────────────
    shootTimer += dt;
    if (shootTimer >= shootInterval) { shoot(); shootTimer = 0.f; }

    // ── Update projectiles ────────────────────────────────────
    for (auto& p : projectiles) p.update(dt);
    projectiles.erase(
        std::remove_if(projectiles.begin(), projectiles.end(),
            [](const Projectile& p) { return !p.active; }),
        projectiles.end());

    // ── Health bar ────────────────────────────────────────────
    float ratio = std::max(0.f, 1.f - (phaseTimer / PHASE_DURATION));
    healthBar.setSize({300.f * ratio, 20.f});
    if      (ratio > 0.5f)  healthBar.setFillColor(sf::Color(220, 30, 30));
    else if (ratio > 0.25f) healthBar.setFillColor(sf::Color(220, 150, 0));
    else                    healthBar.setFillColor(sf::Color(255, 200, 50));
}

// ── shoot ────────────────────────────────────────────────────
void Boss::shoot() {
    float cx = body.getPosition().x + 40.f;
    float cy = body.getPosition().y + 40.f;
    int   count  = (phase == 2) ? 6 : 4;
    float spread = (phase == 2) ? 35.f : 35.f;
    float speed  = (phase == 2) ? 280.f : 250.f;

    for (int i = 0; i < count; i++) {
        float t        = (count > 1) ? static_cast<float>(i) / (count - 1) : 0.5f;
        float angleDeg = -spread / 2.f + spread * t;
        float angleRad = angleDeg * 3.14159f / 180.f;
        sf::Vector2f vel(-speed * std::cos(angleRad), speed * std::sin(angleRad));
        auto& proj = projectiles.emplace_back(cx, cy, vel);
        if (texProjectile.getSize().x > 0) {
            proj.shape.setTexture(&texProjectile);
            proj.shape.setFillColor(sf::Color::White);
        }
    }
}

// ── getTransitionProgress ────────────────────────────────────
float Boss::getTransitionProgress() const {
    if (!transitioning) return 0.f;
    return transitionTimer / TRANSITION_DURATION;
}

bool Boss::isDead() const { return dead; }
sf::FloatRect Boss::getBounds() const { return body.getGlobalBounds(); }
std::vector<Projectile>& Boss::getProjectiles() { return projectiles; }

void Boss::draw(sf::RenderWindow& window) {
    if (dead) return;
    window.draw(body);
    window.draw(eye);
    for (auto& p : projectiles) p.draw(window);
    drawHealthBar(window);
}

void Boss::drawHealthBar(sf::RenderWindow& window) {
    window.draw(healthBarBg);
    window.draw(healthBar);
}
