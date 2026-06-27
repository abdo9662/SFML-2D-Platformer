#include "Player.hpp"
#include "../core/Assets.hpp"
#include <iostream>
#include <cmath>

// Ground Y is where the top of the player must sit when standing.
// The visible ground line is drawn at Y=540 in Game.cpp.
// Player stands ON TOP of it, so top of sprite = 540 - FRAME_H.
static constexpr float GROUND_Y = 540.f;

// ── Constructor ──────────────────────────────────────────────
Player::Player() {
    shape.setSize({static_cast<float>(FRAME_W), static_cast<float>(FRAME_H)});
    shape.setFillColor(sf::Color::White);
    shape.setPosition({100.f, GROUND_Y - FRAME_H});

    if (sheetTex.loadFromFile(Assets::Sprites::PLAYER_SHEET)) {
        hasSheet = true;
    } else {
        std::cout << "Player: could not load player_sheet.png, using fallback\n";
        shape.setFillColor(sf::Color(200, 155, 30));
    }
    applyFrame();
}

// ── resetForLevel ────────────────────────────────────────────
void Player::resetForLevel() {
    shape.setPosition({100.f, GROUND_Y - FRAME_H});
    velocity             = {0.f, 0.f};
    onGround             = true;
    jumpCount            = 0;
    jumpPressedLastFrame = false;
    lives                = maxLives;
    invincible           = false;
    invincibleTimer      = 0.f;
    hitTimer             = 0.f;
    animState            = AnimState::Idle;
    animTimer            = 0.f;
    runToggle            = false;
    facing               = 1.f;
    shape.setFillColor(sf::Color::White);
    applyFrame();
}

// ── applyInput ───────────────────────────────────────────────
bool Player::applyInput(const InputState& input) {
    velocity.x = 0.f;
    if (input.left)  { velocity.x = -speed; facing = -1.f; }
    if (input.right) { velocity.x =  speed; facing =  1.f; }

    bool jumped = false;
    if (input.jump && !jumpPressedLastFrame && jumpCount < maxJumps) {
        velocity.y = jumpForce;
        jumpCount++;
        onGround = false;
        jumped = true;
    }
    jumpPressedLastFrame = input.jump;
    return jumped;
}

// ── update ───────────────────────────────────────────────────
void Player::update(float dt) {
    // Apply gravity — stronger when falling for snappier feel
    if (velocity.y > 0.f)
        velocity.y += gravity * 1.5f * dt;
    else
        velocity.y += gravity * dt;

    shape.move(velocity * dt);

    // ── Ground collision ──────────────────────────────────────
    const float groundTop = GROUND_Y - FRAME_H;
    if (shape.getPosition().y >= groundTop) {
        shape.setPosition({shape.getPosition().x, groundTop});
        velocity.y = 0.f;
        onGround   = true;
        jumpCount  = 0;
    } else {
        onGround = false;
    }

    // ── Left / right bounds ───────────────────────────────────
    float px = shape.getPosition().x;
    if (px < 0.f)          shape.setPosition({0.f,              shape.getPosition().y});
    if (px > 800.f - FRAME_W) shape.setPosition({800.f - FRAME_W, shape.getPosition().y});

    updateAnimation(dt);

    // ── Invincibility blink ───────────────────────────────────
    if (invincible) {
        invincibleTimer -= dt;
        bool visible = static_cast<int>(invincibleTimer * 10) % 2 == 0;
        shape.setFillColor(visible ? sf::Color::White : sf::Color(255,255,255,0));

        if (invincibleTimer <= 0.f) {
            invincible = false;
            shape.setFillColor(sf::Color::White);
        }
    }

    // ── Hit-flash ────────────────────────────────────────────
    if (!invincible && hitTimer > 0.f) {
        hitTimer -= dt;
        if (hitTimer <= 0.f)
            shape.setFillColor(sf::Color::White);
    }
}

// ── updateAnimation ──────────────────────────────────────────
void Player::updateAnimation(float dt) {
    AnimState desired;

    if (hitTimer > 0.f && !invincible) {
        desired = AnimState::Hit;
    } else if (!onGround) {
        desired = AnimState::Jump;
    } else if (std::abs(velocity.x) > 1.f) {
        animTimer += dt;
        if (animTimer >= runFrameTime) {
            animTimer -= runFrameTime;
            runToggle = !runToggle;
        }
        desired = runToggle ? AnimState::RunB : AnimState::RunA;
    } else {
        desired = AnimState::Idle;
        animTimer = 0.f;
    }

    if (desired != animState) {
        animState = desired;
        applyFrame();
    } else if (animState == AnimState::RunA || animState == AnimState::RunB) {
        applyFrame();
    }
}

// ── applyFrame ───────────────────────────────────────────────
void Player::applyFrame() {
    if (!hasSheet) return;

    int frameIdx = 0;
    switch (animState) {
        case AnimState::Idle: frameIdx = 0; break;
        case AnimState::RunA: frameIdx = 1; break;
        case AnimState::RunB: frameIdx = 2; break;
        case AnimState::Jump: frameIdx = 3; break;
        case AnimState::Hit:  frameIdx = 4; break;
    }

    // Flip sprite horizontally when facing left
    if (facing < 0.f) {
        shape.setTextureRect(sf::IntRect(
            {(frameIdx + 1) * FRAME_W, 0},
            {-FRAME_W, FRAME_H}
        ));
    } else {
        shape.setTextureRect(sf::IntRect(
            {frameIdx * FRAME_W, 0},
            {FRAME_W, FRAME_H}
        ));
    }
    shape.setTexture(&sheetTex);
}

// ── onHit ────────────────────────────────────────────────────
bool Player::onHit() {
    if (invincible) return false;

    lives--;
    invincible      = true;
    invincibleTimer = invincibleDuration;
    hitTimer        = hitDuration;
    animState       = AnimState::Hit;
    applyFrame();

    shape.setFillColor(sf::Color(255, 100, 100, 255));
    return true;
}

sf::FloatRect Player::getBounds() const {
    const sf::FloatRect full = shape.getGlobalBounds();
    const float insetX = 8.f;
    const float insetY = 6.f;
    return sf::FloatRect(
        { full.position.x + insetX,          full.position.y + insetY },
        { full.size.x    - insetX * 2.f,     full.size.y - insetY * 2.f }
    );
}

void Player::draw(sf::RenderWindow& window) {
    window.draw(shape);
}
