#pragma once
#include <SFML/Graphics.hpp>

struct InputState {
    bool left  = false;
    bool right = false;
    bool jump  = false;
};

enum class AnimState { Idle, RunA, RunB, Jump, Hit };

class Player {
public:
    Player();

    // Returns true if a jump was actually initiated this frame.
    bool applyInput(const InputState& input);

    void update(float dt);

    // Returns true if a life was actually lost (not blocked by invincibility).
    bool onHit();

    // Resets position, lives, and all timers for a fresh level start.
    void resetForLevel();

    sf::FloatRect getBounds() const;
    void          draw(sf::RenderWindow& window);

    int getLives()    const { return lives; }
    int getMaxLives() const { return maxLives; }

private:
    void updateAnimation(float dt);
    void applyFrame();

    sf::RectangleShape shape;

    // Sprite sheet (5 frames: idle, runA, runB, jump, hit)
    sf::Texture        sheetTex;
    bool               hasSheet = false;
    static constexpr int FRAME_W = 32;
    static constexpr int FRAME_H = 48;

    // Facing direction: +1 right, -1 left
    float facing = 1.f;

    AnimState  animState = AnimState::Idle;
    float      animTimer = 0.f;
    float      runFrameTime = 0.12f;   // seconds per run frame
    bool       runToggle = false;      // alternates RunA / RunB

    sf::Vector2f velocity;
    bool onGround = false;

    // Movement constants
    float speed     = 300.f;
    float jumpForce = -500.f;
    float gravity   = 1200.f;

    // Double-jump
    int  jumpCount            = 0;
    int  maxJumps             = 2;
    bool jumpPressedLastFrame = false;

    // Life system
    int lives    = 3;
    int maxLives = 3;

    // Hit feedback (brief red flash / hit frame)
    float hitTimer    = 0.f;
    float hitDuration = 0.2f;

    // Invincibility window after a hit
    bool  invincible         = false;
    float invincibleTimer    = 0.f;
    float invincibleDuration = 1.5f;
};
