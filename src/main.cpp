// NEON DISTRICT - Endless Cyberpunk Runner
// C++17 + SFML 3.1. Beginner-friendly: everything is drawn with simple shapes.
// No external images, fonts, or sound files are required.

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>
#include <vector>

const unsigned int WINDOW_WIDTH = 1280;
const unsigned int WINDOW_HEIGHT = 720;
const float GROUND_Y = 590.0f;
const float GRAVITY = 1700.0f;

const sf::Color CYAN(0, 235, 255);
const sf::Color PINK(255, 45, 150);
const sf::Color PURPLE(165, 75, 255);
const sf::Color DARK(8, 9, 28);

struct Player
{
    sf::Vector2f position{170.0f, GROUND_Y - 76.0f};
    sf::Vector2f velocity{0.0f, 0.0f};
    bool onGround = true;
};

struct Obstacle
{
    sf::RectangleShape body;
    bool passed = false;
};

struct Orb
{
    sf::CircleShape shape;
    bool collected = false;
};

void drawRect(sf::RenderWindow& window, sf::Vector2f position,
              sf::Vector2f size, sf::Color color)
{
    sf::RectangleShape shape(size);
    shape.setPosition(position);
    shape.setFillColor(color);
    window.draw(shape);
}

bool isTouching(const sf::FloatRect& first, const sf::FloatRect& second)
{
    return first.findIntersection(second).has_value();
}

// Draw a number using seven-segment digits. This avoids needing a font file.
void drawNumber(sf::RenderWindow& window, int number, sf::Vector2f position,
                float scale, sf::Color color)
{
    const int segments[10][7] = {
        {1,1,1,1,1,1,0}, {0,1,1,0,0,0,0}, {1,1,0,1,1,0,1},
        {1,1,1,1,0,0,1}, {0,1,1,0,0,1,1}, {1,0,1,1,0,1,1},
        {1,0,1,1,1,1,1}, {1,1,1,0,0,0,0}, {1,1,1,1,1,1,1},
        {1,1,1,1,0,1,1}
    };

    std::string text = std::to_string(std::max(0, number));
    float digitX = position.x;

    for (char character : text)
    {
        int digit = character - '0';
        float w = 16.0f * scale;
        float h = 28.0f * scale;
        float t = 4.0f * scale;

        // Top, upper-right, lower-right, bottom, lower-left, upper-left, middle.
        sf::Vector2f locations[7] = {
            {digitX + t, position.y},
            {digitX + w - t, position.y + t},
            {digitX + w - t, position.y + h / 2.0f},
            {digitX + t, position.y + h - t},
            {digitX, position.y + h / 2.0f},
            {digitX, position.y + t},
            {digitX + t, position.y + h / 2.0f - t / 2.0f}
        };
        sf::Vector2f sizes[7] = {
            {w - 2*t, t}, {t, h/2 - t}, {t, h/2 - t},
            {w - 2*t, t}, {t, h/2 - t}, {t, h/2 - t},
            {w - 2*t, t}
        };

        for (int i = 0; i < 7; ++i)
        {
            if (segments[digit][i])
                drawRect(window, locations[i], sizes[i], color);
        }
        digitX += 23.0f * scale;
    }
}

void drawBackground(sf::RenderWindow& window, float elapsed, float worldDistance)
{
    window.clear(DARK);

    // Distant skyline with glowing roof lines.
    for (int i = 0; i < 16; ++i)
    {
        float x = static_cast<float>(i * 100) - std::fmod(worldDistance * 0.12f, 100.0f);
        float height = 130.0f + static_cast<float>((i * 53) % 180);
        drawRect(window, {x, GROUND_Y - height}, {76.0f, height},
                 sf::Color(19, 18, 49));
        drawRect(window, {x, GROUND_Y - height}, {76.0f, 3.0f},
                 (i % 2 == 0) ? PURPLE : CYAN);

        for (int row = 0; row < 4; ++row)
        {
            for (int column = 0; column < 2; ++column)
            {
                float wx = x + 13.0f + column * 30.0f;
                float wy = GROUND_Y - height + 25.0f + row * 29.0f;
                if (wy < GROUND_Y - 12.0f)
                    drawRect(window, {wx, wy}, {9.0f, 13.0f},
                             sf::Color(40, 100, 135, 150));
            }
        }
    }

    // Rain streaks.
    for (int i = 0; i < 100; ++i)
    {
        float x = static_cast<float>((i * 137) % WINDOW_WIDTH);
        float y = static_cast<float>((i * 79) % WINDOW_HEIGHT)
                  + elapsed * (260.0f + (i % 4) * 35.0f);
        while (y > WINDOW_HEIGHT) y -= WINDOW_HEIGHT;
        sf::RectangleShape rain({1.5f, 12.0f});
        rain.setPosition({x, y});
        rain.setRotation(sf::degrees(-12.0f));
        rain.setFillColor(sf::Color(100, 190, 255, 90));
        window.draw(rain);
    }

    // Ground and its neon edge.
    drawRect(window, {0.0f, GROUND_Y}, {1280.0f, 130.0f},
             sf::Color(15, 17, 39));
    drawRect(window, {0.0f, GROUND_Y}, {1280.0f, 4.0f}, CYAN);
    drawRect(window, {0.0f, GROUND_Y + 12.0f}, {1280.0f, 2.0f},
             sf::Color(50, 65, 100));
}

void drawPlayer(sf::RenderWindow& window, const Player& player, float elapsed, float speed)
{
    float x = player.position.x;
    float y = player.position.y;
    float runSwing = player.onGround ? std::sin(elapsed * (7.0f + speed / 100.0f)) * 6.0f : 0.0f;
    float bob = player.onGround ? std::abs(std::sin(elapsed * (7.0f + speed / 100.0f))) * 2.0f : 2.0f;

    // Soft glow behind the character.
    sf::CircleShape glow(48.0f);
    glow.setPosition({x - 10.0f, y - 5.0f});
    glow.setFillColor(sf::Color(0, 220, 255, 22));
    window.draw(glow);

    // Legs and boots.
    drawRect(window, {x + 12.0f - runSwing, y + 48.0f + bob}, {14.0f, 21.0f},
             sf::Color(25, 30, 55));
    drawRect(window, {x + 34.0f + runSwing, y + 48.0f + bob}, {14.0f, 21.0f},
             sf::Color(25, 30, 55));
    drawRect(window, {x + 8.0f - runSwing, y + 65.0f + bob}, {20.0f, 9.0f}, PINK);
    drawRect(window, {x + 32.0f + runSwing, y + 65.0f + bob}, {20.0f, 9.0f}, PINK);

    // Armoured torso.
    drawRect(window, {x + 7.0f, y + 25.0f}, {48.0f, 31.0f},
             sf::Color(30, 42, 68));
    drawRect(window, {x + 7.0f, y + 25.0f}, {48.0f, 3.0f}, CYAN);
    drawRect(window, {x + 25.0f, y + 34.0f}, {13.0f, 13.0f}, PINK);
    drawRect(window, {x + 10.0f, y + 39.0f}, {8.0f, 13.0f}, PURPLE);
    drawRect(window, {x + 45.0f, y + 39.0f}, {8.0f, 13.0f}, PURPLE);

    // Helmet, visor and antenna.
    sf::CircleShape helmet(23.0f);
    helmet.setPosition({x + 8.0f, y - 5.0f});
    helmet.setFillColor(sf::Color(45, 55, 82));
    helmet.setOutlineThickness(2.0f);
    helmet.setOutlineColor(CYAN);
    window.draw(helmet);
    drawRect(window, {x + 30.0f, y + 10.0f}, {23.0f, 8.0f}, PINK);
    drawRect(window, {x + 46.0f, y - 12.0f}, {3.0f, 13.0f}, CYAN);
    sf::CircleShape antenna(4.0f);
    antenna.setPosition({x + 43.5f, y - 18.0f});
    antenna.setFillColor(PINK);
    window.draw(antenna);

    // Small animated energy pulse.
    float pulse = 2.0f + (std::sin(elapsed * 8.0f) + 1.0f) * 2.0f;
    sf::CircleShape reactor(pulse);
    reactor.setOrigin({pulse, pulse});
    reactor.setPosition({x + 31.5f, y + 40.5f});
    reactor.setFillColor(sf::Color::White);
    window.draw(reactor);
}

void addObstacle(std::vector<Obstacle>& obstacles, float x, int level)
{
    Obstacle obstacle;
    float height = (std::rand() % 2 == 0) ? 48.0f : 72.0f;
    float width = 32.0f + static_cast<float>(std::rand() % 24);
    obstacle.body.setSize({width, height});
    obstacle.body.setPosition({x, GROUND_Y - height});
    obstacle.body.setFillColor(sf::Color(40, 25, 62));
    obstacle.body.setOutlineThickness(3.0f);
    obstacle.body.setOutlineColor((level % 2 == 0) ? PURPLE : PINK);
    obstacles.push_back(obstacle);
}

void addOrb(std::vector<Orb>& orbs, float x)
{
    Orb orb;
    orb.shape.setRadius(10.0f);
    orb.shape.setOrigin({10.0f, 10.0f});
    orb.shape.setPosition({x, GROUND_Y - 105.0f});
    orb.shape.setFillColor(sf::Color(255, 225, 70));
    orb.shape.setOutlineThickness(3.0f);
    orb.shape.setOutlineColor(PINK);
    orbs.push_back(orb);
}

void drawHud(sf::RenderWindow& window, int score, int level, int lives, int bonus)
{
    drawRect(window, {20.0f, 18.0f}, {310.0f, 82.0f},
             sf::Color(5, 8, 25, 225));
    drawRect(window, {20.0f, 18.0f}, {310.0f, 3.0f}, CYAN);

    drawRect(window, {38.0f, 36.0f}, {75.0f, 3.0f}, PURPLE);
    drawNumber(window, score, {40.0f, 47.0f}, 1.0f, CYAN);

    drawRect(window, {190.0f, 36.0f}, {70.0f, 3.0f}, PINK);
    drawNumber(window, level, {195.0f, 47.0f}, 0.8f, PINK);

    // Lives are shown as small glowing circles.
    for (int i = 0; i < 3; ++i)
    {
        sf::CircleShape life(7.0f);
        life.setPosition({285.0f + i * 12.0f, 48.0f});
        life.setFillColor(i < lives ? PINK : sf::Color(65, 55, 75));
        window.draw(life);
    }

    // Orb bonus indicator.
    drawRect(window, {20.0f, 111.0f}, {130.0f, 30.0f},
             sf::Color(5, 8, 25, 210));
    sf::CircleShape smallOrb(7.0f);
    smallOrb.setPosition({32.0f, 119.0f});
    smallOrb.setFillColor(sf::Color(255, 225, 70));
    window.draw(smallOrb);
    drawNumber(window, bonus, {55.0f, 117.0f}, 0.55f,
               sf::Color(255, 225, 70));
}

void resetGame(Player& player, std::vector<Obstacle>& obstacles,
               std::vector<Orb>& orbs, float& elapsed, float& worldDistance,
               float& spawnTimer, int& lives, int& bonus, bool& gameOver)
{
    player = Player();
    obstacles.clear();
    orbs.clear();
    elapsed = 0.0f;
    worldDistance = 0.0f;
    spawnTimer = 0.0f;
    lives = 3;
    bonus = 0;
    gameOver = false;
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}),
                            "NEON DISTRICT - Endless Runner");
    window.setFramerateLimit(120);

    Player player;
    std::vector<Obstacle> obstacles;
    std::vector<Orb> orbs;

    sf::Clock clock;
    float elapsed = 0.0f;
    float worldDistance = 0.0f;
    float currentSpeed = 390.0f;
    float spawnTimer = 0.0f;
    float orbTimer = 2.5f;
    int lives = 3;
    int bonus = 0;
    bool gameOver = false;

    while (window.isOpen())
    {
        float dt = std::min(clock.restart().asSeconds(), 0.033f);

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape)
                    window.close();

                if (gameOver && (key->code == sf::Keyboard::Key::R ||
                                 key->code == sf::Keyboard::Key::Space))
                {
                    resetGame(player, obstacles, orbs, elapsed, worldDistance,
                              spawnTimer, lives, bonus, gameOver);
                    orbTimer = 2.5f;
                }
            }
        }

        if (!gameOver)
        {
            elapsed += dt;
            int level = 1 + static_cast<int>(elapsed / 15.0f);
            float speed = std::min(390.0f + (level - 1) * 65.0f, 1100.0f);
            currentSpeed = speed;
            worldDistance += speed * dt;
            float spawnGap = std::max(0.78f, 1.45f - (level - 1) * 0.09f);

            // Player movement and jumping.
            if (player.onGround &&
                (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
                 sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
                 sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)))
            {
                player.velocity.y = -690.0f;
                player.onGround = false;
            }

            player.velocity.y += GRAVITY * dt;
            player.position.y += player.velocity.y * dt;

            if (player.position.y + 76.0f >= GROUND_Y)
            {
                player.position.y = GROUND_Y - 76.0f;
                player.velocity.y = 0.0f;
                player.onGround = true;
            }

            // Keep creating obstacles as the run continues.
            spawnTimer += dt;
            if (spawnTimer >= spawnGap)
            {
                spawnTimer = 0.0f;
                addObstacle(obstacles, WINDOW_WIDTH + 30.0f, level);
            }

            // Energy orbs appear regularly above the ground.
            orbTimer -= dt;
            if (orbTimer <= 0.0f)
            {
                addOrb(orbs, WINDOW_WIDTH + 30.0f);
                orbTimer = 3.0f + static_cast<float>(std::rand() % 200) / 100.0f;
            }

            // Move obstacles, detect collisions, and award points for passing them.
            sf::FloatRect playerBounds({player.position.x + 7.0f, player.position.y + 5.0f},
                                       {48.0f, 68.0f});

            for (Obstacle& obstacle : obstacles)
            {
                obstacle.body.move({-speed * dt, 0.0f});

                if (!obstacle.passed &&
                    obstacle.body.getPosition().x + obstacle.body.getSize().x < player.position.x)
                {
                    obstacle.passed = true;
                    bonus += 25 * level;
                }

                if (isTouching(playerBounds, obstacle.body.getGlobalBounds()))
                {
                    obstacle.body.setPosition({-200.0f, -200.0f});
                    --lives;
                    if (lives <= 0)
                        gameOver = true;
                }
            }

            // Move and collect the glowing orbs.
            for (Orb& orb : orbs)
            {
                orb.shape.move({-speed * dt, 0.0f});
                if (!orb.collected &&
                    isTouching(playerBounds, orb.shape.getGlobalBounds()))
                {
                    orb.collected = true;
                    bonus += 100 * level;
                }
            }

            // Remove objects after they leave the screen.
            obstacles.erase(
                std::remove_if(obstacles.begin(), obstacles.end(),
                    [](const Obstacle& item)
                    {
                        return item.body.getPosition().x + item.body.getSize().x < -20.0f ||
                               item.body.getPosition().y < 0.0f;
                    }),
                obstacles.end());

            orbs.erase(
                std::remove_if(orbs.begin(), orbs.end(),
                    [](const Orb& item)
                    {
                        return item.collected || item.shape.getPosition().x < -30.0f;
                    }),
                orbs.end());
        }

        int level = 1 + static_cast<int>(elapsed / 15.0f);
        int score = static_cast<int>(elapsed * 10.0f) + bonus;

        drawBackground(window, elapsed, worldDistance);

        // Draw the floor's repeating neon warning marks.
        for (int i = 0; i < 20; ++i)
        {
            float x = static_cast<float>(i * 85) - std::fmod(worldDistance, 85.0f);
            drawRect(window, {x, GROUND_Y + 22.0f}, {35.0f, 3.0f},
                     sf::Color(45, 70, 105));
        }

        for (const Obstacle& obstacle : obstacles)
        {
            window.draw(obstacle.body);
            // Bright top edge makes the hazard easy to see.
            drawRect(window, {obstacle.body.getPosition().x,
                              obstacle.body.getPosition().y},
                     {obstacle.body.getSize().x, 5.0f}, CYAN);
        }

        for (const Orb& orb : orbs)
        {
            if (!orb.collected)
            {
                sf::CircleShape glow(18.0f);
                glow.setOrigin({18.0f, 18.0f});
                glow.setPosition(orb.shape.getPosition());
                glow.setFillColor(sf::Color(255, 220, 60, 35));
                window.draw(glow);
                window.draw(orb.shape);
            }
        }

        drawPlayer(window, player, elapsed, currentSpeed);
        drawHud(window, score, level, lives, bonus);

        // Level-up banner: a small visual pulse at each new level.
        if (!gameOver && elapsed > 0.0f &&
            elapsed - static_cast<int>(elapsed / 15.0f) * 15.0f < 1.2f)
        {
            drawRect(window, {WINDOW_WIDTH - 180.0f, 28.0f},
                     {150.0f, 42.0f}, sf::Color(15, 12, 40, 220));
            drawNumber(window, level, {WINDOW_WIDTH - 145.0f, 35.0f},
                       0.8f, PINK);
        }

        if (gameOver)
        {
            drawRect(window, {0.0f, 0.0f},
                     {static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)},
                     sf::Color(4, 5, 20, 190));
            drawRect(window, {350.0f, 220.0f}, {580.0f, 270.0f},
                     sf::Color(12, 14, 38));
            drawRect(window, {350.0f, 220.0f}, {580.0f, 4.0f}, PINK);
            drawRect(window, {350.0f, 486.0f}, {580.0f, 4.0f}, CYAN);

            // Text-free game-over screen, built from neon bars and digits.
            drawRect(window, {485.0f, 275.0f}, {310.0f, 7.0f}, PINK);
            drawRect(window, {510.0f, 300.0f}, {260.0f, 7.0f}, PINK);
            drawNumber(window, score, {550.0f, 355.0f}, 2.0f, CYAN);
            drawRect(window, {475.0f, 435.0f}, {330.0f, 5.0f}, PURPLE);
            drawRect(window, {520.0f, 455.0f}, {240.0f, 5.0f}, CYAN);
            drawRect(window, {600.0f, 510.0f}, {80.0f, 5.0f}, PINK);
        }

        window.display();
    }

    return 0;
}
