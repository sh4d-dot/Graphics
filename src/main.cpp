// NEON DISTRICT - beginner-friendly 2D cyberpunk platform game
// C++17 + SFML 3.1. No external images or fonts are required.
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

const unsigned int WINDOW_WIDTH = 1280;
const unsigned int WINDOW_HEIGHT = 720;
const float WORLD_WIDTH = 4200.0f;
const float FLOOR_Y = 610.0f;
const float GRAVITY = 1500.0f;

const sf::Color NEON_CYAN(0, 235, 255);
const sf::Color NEON_PINK(255, 45, 150);
const sf::Color NEON_PURPLE(170, 80, 255);

struct Platform
{
    sf::RectangleShape shape;
};

struct Player
{
    sf::RectangleShape body;
    sf::Vector2f velocity{0.0f, 0.0f};
    bool onGround = false;
    bool facingRight = true;
    int energy = 3;
};

struct Collectible
{
    sf::CircleShape shape;
    bool collected = false;
};

void makeRectangle(sf::RenderWindow& window, sf::Vector2f position,
                   sf::Vector2f size, sf::Color color)
{
    sf::RectangleShape rectangle(size);
    rectangle.setPosition(position);
    rectangle.setFillColor(color);
    window.draw(rectangle);
}

bool overlaps(const sf::FloatRect& first, const sf::FloatRect& second)
{
    return first.findIntersection(second).has_value();
}

void createPlatforms(std::vector<Platform>& platforms)
{
    const float platformData[][3] = {
        {0, FLOOR_Y, 850},
        {950, FLOOR_Y, 650},
        {1680, FLOOR_Y, 720},
        {2480, FLOOR_Y, 650},
        {3210, FLOOR_Y, 990},
        {300, 500, 180},
        {570, 420, 170},
        {1080, 500, 190},
        {1350, 420, 180},
        {1810, 500, 190},
        {2110, 420, 190},
        {2600, 500, 180},
        {2860, 420, 180},
        {3370, 500, 190},
        {3660, 420, 190}
    };

    for (const auto& item : platformData)
    {
        Platform platform;
        platform.shape.setSize({item[2], 24.0f});
        platform.shape.setPosition({item[0], item[1]});
        platform.shape.setFillColor(sf::Color(20, 24, 48));
        platform.shape.setOutlineThickness(2.0f);
        platform.shape.setOutlineColor(NEON_CYAN);
        platforms.push_back(platform);
    }
}

void createCollectibles(std::vector<Collectible>& items)
{
    const float positions[][2] = {
        {380, 455}, {650, 375}, {1150, 455}, {1420, 375},
        {1880, 455}, {2180, 375}, {2670, 455}, {2930, 375},
        {3440, 455}, {3730, 375}
    };

    for (const auto& point : positions)
    {
        Collectible item;
        item.shape.setRadius(11.0f);
        item.shape.setOrigin({11.0f, 11.0f});
        item.shape.setPosition({point[0], point[1]});
        item.shape.setFillColor(sf::Color(255, 220, 70));
        item.shape.setOutlineThickness(3.0f);
        item.shape.setOutlineColor(NEON_PINK);
        items.push_back(item);
    }
}

void drawCity(sf::RenderWindow& window, float cameraX)
{
    // Night sky.
    window.clear(sf::Color(7, 7, 24));

    // Distant buildings move more slowly to create a parallax effect.
    for (int i = 0; i < 30; ++i)
    {
        const float x = i * 180.0f - cameraX * 0.35f;
        const float height = 180.0f + static_cast<float>((i * 67) % 190);
        makeRectangle(window, {x, FLOOR_Y - height}, {135.0f, height}, sf::Color(19, 17, 48));
        makeRectangle(window, {x, FLOOR_Y - height}, {135.0f, 4.0f}, NEON_PURPLE);

    }

    // A few large signs and glowing skyline strips.
    for (int i = 0; i < 12; ++i)
    {
        const float x = i * 370.0f - cameraX * 0.65f;
        makeRectangle(window, {x, 270.0f}, {150.0f, 8.0f}, (i % 2 == 0) ? NEON_PINK : NEON_CYAN);
        makeRectangle(window, {x + 18.0f, 290.0f}, {110.0f, 4.0f}, NEON_PURPLE);
    }

    // Small stars.
    for (int i = 0; i < 90; ++i)
    {
        const float x = static_cast<float>((i * 137) % 1280);
        const float y = static_cast<float>((i * 71) % 300);
        sf::CircleShape star(1.5f);
        star.setPosition({x, y});
        star.setFillColor(sf::Color(190, 210, 255));
        window.draw(star);
    }
}

void drawRain(sf::RenderWindow& window, float cameraX, float elapsed)
{
    for (int i = 0; i < 115; ++i)
    {
        const float x = static_cast<float>((i * 97) % 1280);
        const float y = std::fmod(static_cast<float>(i * 83) + elapsed * (350.0f + (i % 5) * 35.0f), 720.0f);
        sf::RectangleShape drop({1.5f, 13.0f});
        drop.setPosition({x, y});
        drop.setRotation(sf::degrees(-12.0f));
        drop.setFillColor(sf::Color(100, 190, 255, 100));
        window.draw(drop);
    }
    (void)cameraX;
}

void updatePlayer(Player& player, const std::vector<Platform>& platforms, float dt)
{
    const float moveSpeed = 330.0f;
    player.velocity.x = 0.0f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        player.velocity.x = -moveSpeed;
        player.facingRight = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        player.velocity.x = moveSpeed;
        player.facingRight = true;
    }

    // Jump only when standing on a platform.
    if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
         sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
         sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) && player.onGround)
    {
        player.velocity.y = -650.0f;
        player.onGround = false;
    }

    player.velocity.y += GRAVITY * dt;
    const sf::Vector2f oldPosition = player.body.getPosition();
    player.body.move({player.velocity.x * dt, 0.0f});

    // Keep the player inside the level.
    if (player.body.getPosition().x < 0.0f) player.body.setPosition({0.0f, player.body.getPosition().y});
    if (player.body.getPosition().x + player.body.getSize().x > WORLD_WIDTH)
        player.body.setPosition({WORLD_WIDTH - player.body.getSize().x, player.body.getPosition().y});

    // Vertical movement and simple platform landing collision.
    player.body.move({0.0f, player.velocity.y * dt});
    player.onGround = false;

    for (const Platform& platform : platforms)
    {
        const sf::FloatRect playerBounds = player.body.getGlobalBounds();
        const sf::FloatRect platformBounds = platform.shape.getGlobalBounds();
        if (overlaps(playerBounds, platformBounds) && player.velocity.y >= 0.0f &&
            oldPosition.y + player.body.getSize().y <= platform.shape.getPosition().y + 8.0f)
        {
            player.body.setPosition({player.body.getPosition().x,
                                     platform.shape.getPosition().y - player.body.getSize().y});
            player.velocity.y = 0.0f;
            player.onGround = true;
        }
    }

    // Falling off the level resets the player to the start.
    if (player.body.getPosition().y > 900.0f)
    {
        player.body.setPosition({80.0f, 480.0f});
        player.velocity = {0.0f, 0.0f};
        if (player.energy > 0) --player.energy;
    }
}

void drawPlayer(sf::RenderWindow& window, const Player& player)
{
    const sf::Vector2f position = player.body.getPosition();
    const sf::Vector2f size = player.body.getSize();

    // Neon shadow and simple readable character made from shapes.
    sf::RectangleShape glow({size.x + 12.0f, size.y + 12.0f});
    glow.setPosition({position.x - 6.0f, position.y - 6.0f});
    glow.setFillColor(sf::Color(0, 220, 255, 35));
    window.draw(glow);

    window.draw(player.body);
    makeRectangle(window, {position.x + 7.0f, position.y + 9.0f}, {22.0f, 8.0f}, NEON_CYAN);
    makeRectangle(window, {position.x + 8.0f, position.y + 29.0f}, {8.0f, 12.0f}, sf::Color(25, 25, 45));
    makeRectangle(window, {position.x + 23.0f, position.y + 29.0f}, {8.0f, 12.0f}, sf::Color(25, 25, 45));
}

void drawHud(sf::RenderWindow& window, int energy, int collected)
{
    // A compact HUD made from shapes so no font file is needed.
    makeRectangle(window, {20.0f, 20.0f}, {245.0f, 62.0f}, sf::Color(8, 10, 28, 220));
    makeRectangle(window, {20.0f, 20.0f}, {245.0f, 3.0f}, NEON_CYAN);
    for (int i = 0; i < 3; ++i)
    {
        sf::CircleShape heart(8.0f);
        heart.setPosition({35.0f + i * 25.0f, 38.0f});
        heart.setFillColor(i < energy ? NEON_PINK : sf::Color(65, 55, 75));
        window.draw(heart);
    }
    for (int i = 0; i < 10; ++i)
    {
        makeRectangle(window, {125.0f + i * 12.0f, 42.0f}, {7.0f, 14.0f},
                      i < collected ? sf::Color(255, 220, 70) : sf::Color(55, 55, 80));
    }
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "NEON DISTRICT - Cyberpunk Platformer");
    window.setFramerateLimit(120);

    sf::View camera(sf::FloatRect({0.0f, 0.0f}, {static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)}));

    Player player;
    player.body.setSize({38.0f, 48.0f});
    player.body.setPosition({80.0f, 480.0f});
    player.body.setFillColor(NEON_PINK);
    player.body.setOutlineThickness(2.0f);
    player.body.setOutlineColor(sf::Color::White);

    std::vector<Platform> platforms;
    std::vector<Collectible> collectibles;
    createPlatforms(platforms);
    createCollectibles(collectibles);

    sf::Clock clock;
    float elapsed = 0.0f;
    bool showHelp = true;

    while (window.isOpen())
    {
        const float dt = std::min(clock.restart().asSeconds(), 0.033f);
        elapsed += dt;

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) window.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape) window.close();
                if (key->code == sf::Keyboard::Key::H) showHelp = !showHelp;
            }
        }

        updatePlayer(player, platforms, dt);

        // Collect energy orbs by touching them.
        for (Collectible& item : collectibles)
        {
            if (!item.collected && overlaps(player.body.getGlobalBounds(), item.shape.getGlobalBounds()))
                item.collected = true;
        }

        const float playerCenter = player.body.getPosition().x + player.body.getSize().x / 2.0f;
        const float cameraX = std::clamp(playerCenter, WINDOW_WIDTH / 2.0f, WORLD_WIDTH - WINDOW_WIDTH / 2.0f);
        camera.setCenter({cameraX, WINDOW_HEIGHT / 2.0f});
        window.setView(camera);

        drawCity(window, cameraX);
        drawRain(window, cameraX, elapsed);

        for (const Platform& platform : platforms) window.draw(platform.shape);
        for (const Collectible& item : collectibles)
        {
            if (!item.collected)
            {
                sf::CircleShape glow(18.0f);
                glow.setOrigin({18.0f, 18.0f});
                glow.setPosition(item.shape.getPosition());
                glow.setFillColor(sf::Color(255, 210, 60, 35));
                window.draw(glow);
                window.draw(item.shape);
            }
        }
        drawPlayer(window, player);

        // Draw the HUD in screen coordinates so it stays in place while the camera moves.
        window.setView(window.getDefaultView());
        const int collectedCount = static_cast<int>(std::count_if(collectibles.begin(), collectibles.end(),
            [](const Collectible& item) { return item.collected; }));
        drawHud(window, player.energy, collectedCount);

        if (showHelp)
        {
            makeRectangle(window, {20.0f, 96.0f}, {390.0f, 58.0f}, sf::Color(8, 10, 28, 220));
            makeRectangle(window, {20.0f, 96.0f}, {3.0f, 58.0f}, NEON_PINK);
            // Keyboard hints are represented by simple keycap shapes.
            const float keyX[] = {35, 82, 129, 195, 242};
            for (float x : keyX) makeRectangle(window, {x, 112.0f}, {34.0f, 26.0f}, sf::Color(35, 35, 65));
            makeRectangle(window, {43.0f, 120.0f}, {18.0f, 3.0f}, NEON_CYAN); // A
            makeRectangle(window, {90.0f, 120.0f}, {18.0f, 3.0f}, NEON_CYAN); // D
            makeRectangle(window, {137.0f, 120.0f}, {18.0f, 3.0f}, NEON_CYAN); // SPACE
            makeRectangle(window, {203.0f, 120.0f}, {18.0f, 3.0f}, NEON_CYAN); // H
            makeRectangle(window, {250.0f, 120.0f}, {18.0f, 3.0f}, NEON_CYAN); // ESC
        }

        window.display();
    }

    return 0;
}
