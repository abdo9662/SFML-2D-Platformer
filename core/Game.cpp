#include "Game.hpp"
#include <string>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <cstdlib>   // srand
#include <ctime>     // time

// ═════════════════════════════════════════════════════════════
//  Button
// ═════════════════════════════════════════════════════════════

Button::Button(const sf::Font& font, const std::string& text,
               sf::Vector2f pos, sf::Vector2f size, unsigned charSize)
    : label(font)
{
    box.setSize(size);
    box.setPosition(pos);
    box.setFillColor(sf::Color(50, 50, 80));
    box.setOutlineThickness(2.f);
    box.setOutlineColor(sf::Color(120, 120, 200));

    label.setCharacterSize(charSize);
    label.setFillColor(sf::Color::White);
    relabel(text);
}

void Button::relabel(const std::string& text) {
    label.setString(text);
    sf::FloatRect tb = label.getLocalBounds();
    label.setOrigin({tb.position.x + tb.size.x / 2.f,
                     tb.position.y + tb.size.y / 2.f});
    sf::FloatRect bb = box.getGlobalBounds();
    label.setPosition({bb.position.x + bb.size.x / 2.f,
                       bb.position.y + bb.size.y / 2.f});
}

bool Button::isHovered(sf::Vector2f mouse) const {
    return box.getGlobalBounds().contains(mouse);
}

void Button::setHovered(bool on) {
    box.setFillColor(on ? sf::Color(80, 80, 140) : sf::Color(50, 50, 80));
}

void Button::draw(sf::RenderWindow& w) {
    w.draw(box);
    w.draw(label);
}

// ═════════════════════════════════════════════════════════════
//  Game — constructor
// ═════════════════════════════════════════════════════════════

Game::Game()
    : window(sf::VideoMode({800, 600}), "ASHEN RUN"),
      hudText(font),
      bossPhaseText(font)
{
    // Seed random once so each run has a different obstacle pattern.
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    if (!font.openFromFile("assets/fonts/arial.ttf"))
        throw std::runtime_error("Failed to load font: assets/fonts/arial.ttf");

    // ── Jump sound ────────────────────────────────────────────
    if (!jumpBuffer.loadFromFile(Assets::Audio::JUMP))
        std::cout << "Failed to load jump sound\n";
    jumpSound.emplace(jumpBuffer);
    jumpSound->setVolume(5.f);

    // ── Damage sound ──────────────────────────────────────────
    if (!damageBuffer.loadFromFile(Assets::Audio::DAMAGE))
        std::cout << "Failed to load damage sound\n";
    damageSound.emplace(damageBuffer);
    damageSound->setVolume(40.f);

    if (!keyBuffer.loadFromFile(Assets::Audio::KEY))
        std::cout << "Failed to load key sound\n";
    keySound.emplace(keyBuffer);
    keySound->setVolume(40.f);

    // ── Lost-level sound ──────────────────────────────────────
    if (!lostBuffer.loadFromFile(Assets::Audio::LOST))
        std::cout << "Failed to load lost sound\n";
    lostSound.emplace(lostBuffer);
    lostSound->setVolume(70.f);

    // ── Pass-level sound ──────────────────────────────────────
    if (!passBuffer.loadFromFile(Assets::Audio::PASS))
        std::cout << "Failed to load pass sound\n";
    passSound.emplace(passBuffer);
    passSound->setVolume(70.f);

    // ── Boss-defeat sound ─────────────────────────────────────
    if (!bossDefeatBuffer.loadFromFile(Assets::Audio::BOSS_DEFEAT))
        std::cout << "Failed to load boss defeat sound\n";
    bossDefeatSound.emplace(bossDefeatBuffer);
    bossDefeatSound->setVolume(80.f);

    // ── HUD texts ─────────────────────────────────────────────
    // font is already set via the initializer list above; just configure style.
    hudText.setCharacterSize(20);
    hudText.setFillColor(sf::Color::White);
    hudText.setPosition({10.f, 10.f});

    bossPhaseText.setCharacterSize(16);
    bossPhaseText.setFillColor(sf::Color(255, 200, 0));
    bossPhaseText.setPosition({10.f, 40.f});

    // ── Home buttons ──────────────────────────────────────────
    btnPlay    .emplace(font, "PLAY", sf::Vector2f{300.f, 230.f}, sf::Vector2f{200.f, 55.f}, 26);
    btnTeam    .emplace(font, "TEAM", sf::Vector2f{300.f, 310.f}, sf::Vector2f{200.f, 55.f}, 26);
    btnQuitHome.emplace(font, "QUIT", sf::Vector2f{300.f, 390.f}, sf::Vector2f{200.f, 55.f}, 26);

    // ── Level-win buttons ─────────────────────────────────────
    btnContinue.emplace(font, "CONTINUE", sf::Vector2f{230.f, 260.f}, sf::Vector2f{160.f, 50.f}, 20);
    btnRetryWin.emplace(font, "RETRY",    sf::Vector2f{410.f, 260.f}, sf::Vector2f{160.f, 50.f}, 20);
    btnHomeWin .emplace(font, "HOME",     sf::Vector2f{230.f, 330.f}, sf::Vector2f{160.f, 50.f}, 20);
    btnQuitWin .emplace(font, "QUIT",     sf::Vector2f{410.f, 330.f}, sf::Vector2f{160.f, 50.f}, 20);

    // ── Game-over buttons ─────────────────────────────────────
    btnRetryOver.emplace(font, "RETRY", sf::Vector2f{230.f, 300.f}, sf::Vector2f{160.f, 50.f}, 20);
    btnHomeOver .emplace(font, "HOME",  sf::Vector2f{410.f, 300.f}, sf::Vector2f{160.f, 50.f}, 20);
    btnQuitOver .emplace(font, "QUIT",  sf::Vector2f{320.f, 370.f}, sf::Vector2f{160.f, 50.f}, 20);

    // ── Team back button ──────────────────────────────────────
    btnBackTeam.emplace(font, "< BACK", sf::Vector2f{320.f, 490.f}, sf::Vector2f{160.f, 50.f}, 20);

    // ── Boss victory → Team button ────────────────────────────
    btnNextToTeam.emplace(font, "NEXT", sf::Vector2f{320.f, 370.f}, sf::Vector2f{160.f, 50.f}, 22);

    // ── Home background ───────────────────────────────────────
    if (homeBgTex.loadFromFile(Assets::Sprites::HOME_BG)) {
        homeBgSprite.emplace(homeBgTex);
        // Scale to fill window if needed
        auto ts = homeBgTex.getSize();
        homeBgSprite->setScale({800.f / ts.x, 600.f / ts.y});
    }

    // Start menu music
    playMenuMusic();
}

// ═════════════════════════════════════════════════════════════
//  Music helpers
// ═════════════════════════════════════════════════════════════

void Game::playMenuMusic() {
    if (!music.openFromFile(Assets::Audio::MENU)) {
        std::cout << "Failed to load menu music\n";
        return;
    }
    music.setLooping(true);
    music.setVolume(40.f);
    music.play();
}

std::string Game::getLevelMusic(int level) {
    switch (level) {
        case 1: return Assets::Audio::LEVEL1;
        case 2: return Assets::Audio::LEVEL2;
        case 3: return Assets::Audio::LEVEL3;
        case 4: return Assets::Audio::LEVEL4;
        case 5: return Assets::Audio::BOSS;
        default: return "";
    }
}

void Game::playLevelMusic(int level) {
    const std::string path = getLevelMusic(level);
    if (path.empty()) return;

    if (!music.openFromFile(path)) {
        std::cout << "Music failed: " << path << "\n";
        return;
    }
    music.setLooping(true);
    music.setVolume(40.f);
    music.play();
}

// ═════════════════════════════════════════════════════════════
//  Level / screen helpers
// ═════════════════════════════════════════════════════════════

void Game::loadLevel(int level) {
    // Cut off any win/lose sound that may still be playing
    if (lostSound)       lostSound->stop();
    if (passSound)       passSound->stop();
    if (bossDefeatSound) bossDefeatSound->stop();

    currentLevel = level;
    levelSystem.loadLevel(level);

    world.currentLevel  = level;
    world.keysCollected = 0;
    world.keysRequired  = levelSystem.getCurrentLevel().keysRequired;

    world.obstacles.clear();
    world.keys.clear();
    spawner.reset();

    if (level == 5)
        world.boss.reset();

    world.player.resetForLevel();
    screen = Screen::Playing;
    levelSoundPlayed = false;
    playLevelMusic(level);
    loadBackground(level);
}

void Game::goHome() {
    // Cut off any win/lose/boss sound that may still be playing
    if (lostSound)       lostSound->stop();
    if (passSound)       passSound->stop();
    if (bossDefeatSound) bossDefeatSound->stop();

    currentLevel = 1;
    screen = Screen::Home;
    playMenuMusic();
}

void Game::loadBackground(int level) {
    background = std::make_unique<ParallaxBackground>();

    switch (level) {
        case 1:
            background->load(Assets::Background::Level1::BG,
                             Assets::Background::Level1::MID,
                             Assets::Background::Level1::FG);
            break;
        case 2:
            background->load(Assets::Background::Level2::BG,
                             Assets::Background::Level2::MID,
                             Assets::Background::Level2::FG);
            break;
        case 3:
            background->load(Assets::Background::Level3::BG,
                             Assets::Background::Level3::MID,
                             Assets::Background::Level3::FG);
            break;
        case 4:
            background->load(Assets::Background::Level4::BG,
                             Assets::Background::Level4::MID,
                             Assets::Background::Level4::FG);
            break;
        case 5:
            background->load(Assets::Background::Boss::BG,
                             Assets::Background::Boss::MID,
                             Assets::Background::Boss::FG);
            break;
        default:
            break;
    }
}

// ═════════════════════════════════════════════════════════════
//  Main loop
// ═════════════════════════════════════════════════════════════

void Game::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;

        processEvents();
        update(dt);
        render();
    }
}

// ═════════════════════════════════════════════════════════════
//  processEvents
// ═════════════════════════════════════════════════════════════

void Game::processEvents() {
    const sf::Vector2f mouse(sf::Vector2f(sf::Mouse::getPosition(window)));

    // Hover highlights — only for screens that show buttons
    auto hover = [&](std::optional<Button>& b) {
        if (b) b->setHovered(b->isHovered(mouse));
    };

    switch (screen) {
        case Screen::Home:
            hover(btnPlay); hover(btnTeam); hover(btnQuitHome);
            break;
        case Screen::LevelWin:
            hover(btnContinue); hover(btnRetryWin);
            hover(btnHomeWin);  hover(btnQuitWin);
            break;
        case Screen::BossVictory:
            hover(btnNextToTeam);
            break;
        case Screen::GameOver:
            hover(btnRetryOver); hover(btnHomeOver); hover(btnQuitOver);
            break;
        case Screen::Team:
            hover(btnBackTeam);
            break;
        default:
            break;
    }

    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (click->button == sf::Mouse::Button::Left) {
                const sf::Vector2f pos(sf::Vector2f(click->position));
                switch (screen) {
                    case Screen::Home:         handleHomeClick(pos);         break;
                    case Screen::LevelWin:     handleLevelWinClick(pos);     break;
                    case Screen::GameOver:     handleGameOverClick(pos);     break;
                    case Screen::BossVictory:  handleBossVictoryClick(pos);  break;
                    case Screen::Team:         handleTeamClick(pos);         break;
                    default: break;
                }
            }
        }
    }
}

// ── Click handlers ─────────────────────────────────────────────

void Game::handleHomeClick(sf::Vector2f m) {
    if      (btnPlay     && btnPlay    ->isHovered(m)) loadLevel(1);
    else if (btnTeam     && btnTeam    ->isHovered(m)) screen = Screen::Team;
    else if (btnQuitHome && btnQuitHome->isHovered(m)) window.close();
}

void Game::handleLevelWinClick(sf::Vector2f m) {
    if (btnContinue && btnContinue->isHovered(m)) {
        if (currentLevel >= 5) goHome();
        else                   loadLevel(currentLevel + 1);
    }
    else if (btnRetryWin && btnRetryWin->isHovered(m)) loadLevel(currentLevel);
    else if (btnHomeWin  && btnHomeWin ->isHovered(m)) goHome();
    else if (btnQuitWin  && btnQuitWin ->isHovered(m)) window.close();
}

void Game::handleGameOverClick(sf::Vector2f m) {
    if      (btnRetryOver && btnRetryOver->isHovered(m)) loadLevel(currentLevel);
    else if (btnHomeOver  && btnHomeOver ->isHovered(m)) goHome();
    else if (btnQuitOver  && btnQuitOver ->isHovered(m)) window.close();
}

void Game::handleTeamClick(sf::Vector2f m) {
    if (btnBackTeam && btnBackTeam->isHovered(m)) {
        if (bossDefeatSound) bossDefeatSound->stop();
        screen = Screen::Home;
    }
}

// ═════════════════════════════════════════════════════════════
//  update
// ═════════════════════════════════════════════════════════════

void Game::update(float dt) {
    // ── Loading screen ────────────────────────────────────────
    if (screen == Screen::Loading) {
        loadingTimer += dt;
        if (loadingTimer >= loadingDuration) {
            screen = Screen::Home;
        }
        return;
    }

    if (screen != Screen::Playing) return;

    world.currentLevel = currentLevel;

    InputState input;
    input.left  = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
    input.right = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
    input.jump  = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);

    // applyInput returns true only when a jump is actually initiated
    // (respects jumpCount < maxJumps), so the sound never fires on a
    // dead Space press when both jumps are already spent.
    if (world.player.applyInput(input)) {
        if (jumpSound) jumpSound->play();
    }

    if (background)
        background->update(dt);

    if (currentLevel < 5)
        spawner.update(dt, world, levelSystem.getCurrentLevel());

    world.update(dt);

    // Resolve collisions and play damage sound if the player was hit.
    const int livesBefore = world.player.getLives();
    collision.resolve(world);
    if (world.player.getLives() < livesBefore) {
        if (damageSound) damageSound->play();
    }

    world.clearInactive();

    if (world.player.getLives() <= 0) {
        if (!levelSoundPlayed) {
            music.stop();
            if (lostSound) lostSound->play();
            levelSoundPlayed = true;
        }
        screen = Screen::GameOver;
        return;
    }
    if (currentLevel < 5 && world.keysCollected >= world.keysRequired) {
        if (!levelSoundPlayed) {
            music.stop();
            if (passSound) passSound->play();
            levelSoundPlayed = true;
        }
        screen = Screen::LevelWin;
        return;
    }
    if (currentLevel == 5 && world.boss.isDead()) {
        if (!levelSoundPlayed) {
            music.stop();
            if (bossDefeatSound) bossDefeatSound->play();
            levelSoundPlayed = true;
        }
        screen = Screen::BossVictory;
        return;
    }
}

// ═════════════════════════════════════════════════════════════
//  render
// ═════════════════════════════════════════════════════════════

void Game::render() {
    window.clear(sf::Color(20, 20, 40));

    if (background)
        background->draw(window);

    switch (screen) {
        case Screen::Loading:      renderLoading();      break;
        case Screen::Home:         renderHome();         break;
        case Screen::Playing:      renderPlaying();      break;
        case Screen::LevelWin:     renderLevelWin();     break;
        case Screen::GameOver:     renderGameOver();     break;
        case Screen::BossVictory:  renderBossVictory();  break;
        case Screen::Team:         renderTeam();         break;
    }
    window.display();
}

// ── Utility: centred sf::Text ──────────────────────────────────

static sf::Text makeCentred(const sf::Font& font, const std::string& str,
                             unsigned size, sf::Color color, float cx, float cy,
                             sf::Text::Style style = sf::Text::Regular)
{
    sf::Text t(font);
    t.setString(str);
    t.setCharacterSize(size);
    t.setFillColor(color);
    t.setStyle(style);
    sf::FloatRect r = t.getLocalBounds();
    t.setOrigin({r.position.x + r.size.x / 2.f, r.position.y + r.size.y / 2.f});
    t.setPosition({cx, cy});
    return t;
}

// ── renderLoading ──────────────────────────────────────────────

void Game::renderLoading() {
    window.clear(sf::Color(8, 8, 16));

    // ── Title ─────────────────────────────────────────────────
    window.draw(makeCentred(font, "ASHEN RUN", 62,
        sf::Color(200, 130, 50), 400.f, 180.f, sf::Text::Bold));
    window.draw(makeCentred(font, "Prepare to suffer.", 18,
        sf::Color(120, 100, 80), 400.f, 248.f));

    // ── Progress bar ──────────────────────────────────────────
    const float progress = std::min(loadingTimer / loadingDuration, 1.f);
    const float barW     = 400.f;
    const float barH     = 10.f;
    const float barX     = (800.f - barW) / 2.f;
    const float barY     = 360.f;

    // background track
    sf::RectangleShape track({barW, barH});
    track.setPosition({barX, barY});
    track.setFillColor(sf::Color(40, 35, 28));
    track.setOutlineThickness(1.f);
    track.setOutlineColor(sf::Color(90, 70, 40));
    window.draw(track);

    // filled portion
    if (progress > 0.f) {
        sf::RectangleShape fill({barW * progress, barH});
        fill.setPosition({barX, barY});
        fill.setFillColor(sf::Color(210, 120, 30));
        window.draw(fill);

        // bright leading edge glow
        sf::RectangleShape glow({3.f, barH});
        glow.setPosition({barX + barW * progress - 3.f, barY});
        glow.setFillColor(sf::Color(255, 210, 100));
        window.draw(glow);
    }

    // ── "LOADING..." pulsing text ─────────────────────────────
    const float pulse = 0.5f + 0.5f * std::sin(loadingTimer * 4.f);
    const uint8_t alpha = static_cast<uint8_t>(140 + 115 * pulse);
    window.draw(makeCentred(font, "LOADING...", 16,
        sf::Color(160, 130, 80, alpha), 400.f, 390.f));
}

// ── renderHome ─────────────────────────────────────────────────

void Game::renderHome() {
    if (homeBgSprite) window.draw(*homeBgSprite);

    window.draw(makeCentred(font, "ASHEN RUN", 54,
        sf::Color(200, 130, 50), 400.f, 130.f, sf::Text::Bold));
    window.draw(makeCentred(font, "A / D  move     SPACE  jump", 15,
        sf::Color(160, 160, 200), 400.f, 190.f));

    if (btnPlay)     btnPlay    ->draw(window);
    if (btnTeam)     btnTeam    ->draw(window);
    if (btnQuitHome) btnQuitHome->draw(window);
}

// ── renderPlaying ──────────────────────────────────────────────

void Game::renderPlaying() {
    // ── Ground ────────────────────────────────────────────────
    // Dark base slab
    sf::RectangleShape groundBase({800.f, 60.f});
    groundBase.setFillColor(sf::Color(22, 18, 14));
    groundBase.setPosition({0.f, 540.f});
    window.draw(groundBase);

    // Stone tile row — repeating rectangles with gaps
    const float tileW = 80.f, tileH = 14.f, tileY = 540.f;
    for (int i = 0; i < 10; ++i) {
        sf::RectangleShape tile({tileW - 2.f, tileH});
        tile.setPosition({i * tileW + 1.f, tileY});
        tile.setFillColor(sf::Color(55, 48, 38));
        window.draw(tile);
        // inner highlight
        sf::RectangleShape hi({tileW - 6.f, 2.f});
        hi.setPosition({i * tileW + 3.f, tileY + 2.f});
        hi.setFillColor(sf::Color(75, 66, 52));
        window.draw(hi);
    }

    // Top edge bright line
    sf::RectangleShape topEdge({800.f, 2.f});
    topEdge.setFillColor(sf::Color(100, 85, 60));
    topEdge.setPosition({0.f, 540.f});
    window.draw(topEdge);

    for (auto& o : world.obstacles) o.draw(window);
    for (auto& k : world.keys)      k.draw(window);
    world.player.draw(window);
    if (currentLevel == 5) world.boss.draw(window);

    std::string hud = "LEVEL: " + std::to_string(currentLevel);
    if (currentLevel < 5)
        hud += "   Keys: " + std::to_string(world.keysCollected)
             + " / "       + std::to_string(world.keysRequired);
    hud += "   Lives: " + std::to_string(world.player.getLives());
    hudText.setString(hud);
    window.draw(hudText);

    if (currentLevel == 5 && !world.boss.isDead()) {
        if (!world.boss.isTransitioning()) {
            float rem = Boss::PHASE_DURATION - world.boss.getPhaseTimer();
            if (rem < 0.f) rem = 0.f;
            bossPhaseText.setString("BOSS  Phase " + std::to_string(world.boss.getPhase())
                                  + "   Time: " + std::to_string(static_cast<int>(rem)) + "s");
            window.draw(bossPhaseText);
        }

        if (world.boss.isTransitioning()) {
            const float progress = world.boss.getTransitionProgress();

            float alpha = (progress < 0.5f) ? progress * 2.f : (1.f - progress) * 2.f;
            sf::RectangleShape overlay({800.f, 600.f});
            overlay.setFillColor(sf::Color(0, 0, 0, static_cast<std::uint8_t>(180 * alpha)));
            window.draw(overlay);

            const float pulse     = 1.f + 0.08f * std::sin(progress * 3.14159f * 6.f);
            const unsigned titleSize = static_cast<unsigned>(52 * pulse);

            window.draw(makeCentred(font, "PHASE  2", titleSize,
                sf::Color(255, 200, 0), 400.f, 260.f, sf::Text::Bold));
            window.draw(makeCentred(font, "The boss is enraged!", 22,
                sf::Color(255, 120, 120), 400.f, 330.f));
        }
    }
}

// ── renderLevelWin ─────────────────────────────────────────────

void Game::renderLevelWin() {
    if (homeBgSprite) window.draw(*homeBgSprite);

    const bool final = (currentLevel == 5);

    window.draw(makeCentred(font,
        final ? "YOU WIN!" : "LEVEL COMPLETE!", 46,
        final ? sf::Color(255, 215, 0) : sf::Color(100, 255, 120),
        400.f, 160.f, sf::Text::Bold));

    window.draw(makeCentred(font,
        final ? "Boss defeated! Great job!" :
                "Level " + std::to_string(currentLevel) + " cleared!",
        20, sf::Color(200, 200, 200), 400.f, 220.f));

    if (btnContinue) { btnContinue->relabel(final ? "FINISH" : "CONTINUE"); btnContinue->draw(window); }
    if (btnRetryWin) btnRetryWin->draw(window);
    if (btnHomeWin)  btnHomeWin ->draw(window);
    if (btnQuitWin)  btnQuitWin ->draw(window);
}

// ── renderGameOver ─────────────────────────────────────────────

void Game::renderGameOver() {
    if (homeBgSprite) window.draw(*homeBgSprite);

    window.draw(makeCentred(font, "GAME OVER", 52,
        sf::Color(255, 80, 80), 400.f, 160.f, sf::Text::Bold));
    window.draw(makeCentred(font,
        "You ran out of lives on Level " + std::to_string(currentLevel),
        19, sf::Color(200, 200, 200), 400.f, 230.f));

    if (btnRetryOver) btnRetryOver->draw(window);
    if (btnHomeOver)  btnHomeOver ->draw(window);
    if (btnQuitOver)  btnQuitOver ->draw(window);
}

// ── renderBossVictory ──────────────────────────────────────────

void Game::renderBossVictory() {
    window.clear(sf::Color(8, 5, 2));

    if (homeBgSprite) window.draw(*homeBgSprite);

    // Dark overlay so text pops
    sf::RectangleShape overlay({800.f, 600.f});
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    window.draw(overlay);

    // Gold title
    window.draw(makeCentred(font, "GREAT JOB!", 58,
        sf::Color(255, 215, 0), 400.f, 150.f, sf::Text::Bold));

    // Subtitle
    window.draw(makeCentred(font, "You defeated the", 22,
        sf::Color(200, 180, 140), 400.f, 228.f));

    // Boss name — big and menacing
    window.draw(makeCentred(font, "EYENDER", 46,
        sf::Color(220, 80, 50), 400.f, 278.f, sf::Text::Bold));

    // Flavour line
    window.draw(makeCentred(font, "The darkness has been vanquished.", 17,
        sf::Color(140, 120, 90), 400.f, 328.f));

    // NEXT button
    if (btnNextToTeam) btnNextToTeam->draw(window);
}

void Game::handleBossVictoryClick(sf::Vector2f m) {
    if (btnNextToTeam && btnNextToTeam->isHovered(m))
        screen = Screen::Team;
}

// ── renderTeam ─────────────────────────────────────────────────

void Game::renderTeam() {
    if (homeBgSprite) window.draw(*homeBgSprite);

    window.draw(makeCentred(font, "OUR TEAM", 46,
        sf::Color(100, 180, 255), 400.f, 100.f, sf::Text::Bold));

    sf::RectangleShape line({500.f, 2.f});
    line.setFillColor(sf::Color(80, 80, 130));
    line.setPosition({150.f, 155.f});
    window.draw(line);

    struct Row { std::string text; unsigned sz; sf::Color col; float y; };
    const std::vector<Row> rows = {
        { "Thanks to our amazing team who built this funny game:", 17, sf::Color(180,180,220), 190.f },
        { "Abbes Abderrahmane",       28, sf::Color(255,220,80),  240.f },
        { "and",                      16, sf::Color(160,160,200), 280.f },
        { "Safae Aabane",             28, sf::Color(255,220,80),  315.f },
        { "Hope you enjoyed playing!", 16, sf::Color(120,200,120), 370.f },
    };
    for (const auto& r : rows)
        window.draw(makeCentred(font, r.text, r.sz, r.col, 400.f, r.y));

    if (btnBackTeam) btnBackTeam->draw(window);
}
