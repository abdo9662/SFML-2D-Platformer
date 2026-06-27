#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Assets.hpp"
#include "ParallaxBackground.hpp"
#include <optional>
#include <memory>
#include <string>
#include "../world/World.hpp"
#include "../systems/CollisionSystem.hpp"
#include "../systems/Spawner.hpp"
#include "../gameplay/LevelSystem.hpp"

enum class Screen {
    Loading,
    Home,
    Playing,
    LevelWin,
    GameOver,
    BossVictory,
    Team,
};

struct Button {
    sf::RectangleShape box;
    sf::Text label;

    Button(const sf::Font& font, const std::string& text,
           sf::Vector2f pos, sf::Vector2f size, unsigned charSize = 22);

    void relabel(const std::string& text);
    bool isHovered(sf::Vector2f mouse) const;
    void setHovered(bool on);
    void draw(sf::RenderWindow& w);
};

class Game {
public:
    Game();
    void run();

private:
    void processEvents();
    void update(float dt);
    void render();

    void renderHome();
    void renderLoading();
    void renderPlaying();
    void renderLevelWin();
    void renderGameOver();
    void renderBossVictory();
    void renderTeam();

    void handleHomeClick(sf::Vector2f mouse);
    void handleLevelWinClick(sf::Vector2f mouse);
    void handleGameOverClick(sf::Vector2f mouse);
    void handleBossVictoryClick(sf::Vector2f mouse);
    void handleTeamClick(sf::Vector2f mouse);

    void loadLevel(int level);
    void goHome();

    // Music system
    std::string getLevelMusic(int level);
    void playLevelMusic(int level);
    void playMenuMusic();

    // Background system
    void loadBackground(int level);
    std::unique_ptr<ParallaxBackground> background;

    // Home / menu screen background
    sf::Texture              homeBgTex;
    std::optional<sf::Sprite> homeBgSprite;

    sf::RenderWindow window;
    Screen screen = Screen::Loading;
    int currentLevel = 1;

    // Loading screen
    float loadingTimer    = 0.f;
    float loadingDuration = 3.f;   // seconds the loading screen shows

    World world;
    CollisionSystem collision;
    Spawner spawner;
    LevelSystem levelSystem;

    // font must be declared before any sf::Text members: members are
    // constructed in declaration order, so font is ready when hudText
    // and bossPhaseText are initialised.
    sf::Font font;

    // Audio
    sf::Music music;
    sf::SoundBuffer jumpBuffer;
    sf::SoundBuffer keyBuffer;
    sf::SoundBuffer damageBuffer;
    sf::SoundBuffer lostBuffer;
    sf::SoundBuffer passBuffer;
    sf::SoundBuffer bossDefeatBuffer;
    std::optional<sf::Sound> jumpSound;
    std::optional<sf::Sound> keySound;
    std::optional<sf::Sound> damageSound;
    std::optional<sf::Sound> lostSound;
    std::optional<sf::Sound> passSound;
    std::optional<sf::Sound> bossDefeatSound;

    // Track whether transition sounds have already been played
    bool levelSoundPlayed = false;

    // Declared after font — sf::Text holds a pointer to the font object.
    sf::Text hudText;
    sf::Text bossPhaseText;

    std::optional<Button> btnPlay;
    std::optional<Button> btnTeam;
    std::optional<Button> btnQuitHome;

    std::optional<Button> btnContinue;
    std::optional<Button> btnRetryWin;
    std::optional<Button> btnHomeWin;
    std::optional<Button> btnQuitWin;

    std::optional<Button> btnRetryOver;
    std::optional<Button> btnHomeOver;
    std::optional<Button> btnQuitOver;

    std::optional<Button> btnBackTeam;
    std::optional<Button> btnNextToTeam;
};
