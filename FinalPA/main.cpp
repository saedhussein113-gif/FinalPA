#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>
#include <memory>
#include <ctime>
#include "Player.h"
#include "Ghost.h"
#include "NetworkServer.h"

using namespace std;


enum GameState { MENU, PLAYING, GAME_OVER, WIN };

vector<string> map = {
    "############################",
    "#P............#............#",
    "#.####.#####..#..#####.####",
    "#..........................#",
    "#.####.#.##########.#.####.#",
    "#......#.....##.....#......#",
    "######.##### ## #####.######",
    "#............##............#",
    "#.####.#####.##.#####.####.#",
    "#..........................#",
    "############################"
};

vector<string> originalMap = map;

bool isWall(int r, int c)
{
    return r < 0 || r >= map.size() ||
        c < 0 || c >= map[r].size() ||
        map[r][c] == '#';
}


bool checkCollision(Player& player, vector<unique_ptr<Ghost>>& ghosts)
{
    for (auto& ghost : ghosts)
        if (player.getRow() == ghost->getRow() &&
            player.getCol() == ghost->getCol())
            return true;
    return false;
}

void resetGame(Player& player, vector<unique_ptr<Ghost>>& ghosts)
{
    map = originalMap;
    player.setPosition(1, 1);

    ghosts.clear();
    ghosts.push_back(make_unique<ChaserGhost>(3, 26));
    ghosts.push_back(make_unique<RandomGhost>(9, 5));
    ghosts.push_back(make_unique<AmbushGhost>(9, 22));
}



void drawMap(sf::RenderWindow& window)
{
    for (int r = 0; r < map.size(); r++)
    {
        for (int c = 0; c < map[r].size(); c++)
        {
            if (map[r][c] == '#')
            {
                sf::RectangleShape wall(sf::Vector2f(TILE - 4, TILE - 4));
                wall.setPosition(sf::Vector2f(c * TILE + 2, r * TILE + 2));
                wall.setFillColor(sf::Color::Black);
                wall.setOutlineThickness(2);
                wall.setOutlineColor(sf::Color(0, 40, 255));
                window.draw(wall);
            }
            else if (map[r][c] == '.')
            {
                sf::CircleShape pellet(3);
                pellet.setPosition(sf::Vector2f(c * TILE + 14, r * TILE + 14));
                pellet.setFillColor(sf::Color(255, 190, 160));
                window.draw(pellet);
            }
        }
    }
}



void drawMenu(sf::RenderWindow& window)
{
    // Load font
    sf::Font font("PressStart2P-Regular.ttf"); 

    // title
    sf::Text title(font);
    title.setString("PAC-MAN");
    title.setCharacterSize(48);
    title.setFillColor(sf::Color::Yellow);
    title.setPosition({ 300, 80 });

	// start text
    sf::Text startText(font);
    startText.setString("Press ENTER to Start");
    startText.setCharacterSize(20);
    startText.setFillColor(sf::Color::White);
    startText.setPosition({ 260, 170 });

    // exit text
    sf::Text exitText(font);
    exitText.setString("Press ESC to Exit");
    exitText.setCharacterSize(20);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition({ 280, 210 });

    //Pac-Man icon
    sf::CircleShape pacman(30);
    pacman.setFillColor(sf::Color::Yellow);
    pacman.setPosition({ 380, 260 });

    // Draw everything
    window.draw(title);
    window.draw(startText);
    window.draw(exitText);
    window.draw(pacman);
}


 void drawGameOver(sf::RenderWindow & window)
 {
        // Load font 
        sf::Font font("PressStart2P-Regular.ttf"); 

        // title
        sf::Text title(font);
        title.setString("GAME OVER");
        title.setCharacterSize(48);
        title.setFillColor(sf::Color::Red);
        title.setPosition({ 260, 90 });

        // restart text
        sf::Text restartText(font);
        restartText.setString("Press ENTER to Play Again");
        restartText.setCharacterSize(20);
        restartText.setFillColor(sf::Color::White);
        restartText.setPosition({ 220, 180 });

        // exit text
        sf::Text exitText(font);
        exitText.setString("Press ESC to Exit");
        exitText.setCharacterSize(20);
        exitText.setFillColor(sf::Color::White);
        exitText.setPosition({ 280, 220 });

        sf::CircleShape pacman(30);
        pacman.setFillColor(sf::Color::Yellow);
        pacman.setPosition({ 380, 270 });

        // Draw everything
        window.draw(title);
        window.draw(restartText);
        window.draw(exitText);
        window.draw(pacman);
 }



void drawWinScreen(sf::RenderWindow& window)
{
    sf::Font font("PressStart2P-Regular.ttf");

    sf::Text text(font);
    text.setString("YOU WIN!");
    text.setCharacterSize(42);
    text.setFillColor(sf::Color::Yellow);
    text.setPosition({ 310, 120 });

    sf::Text restart(font);
    restart.setString("Press ENTER to Play Again");
    restart.setCharacterSize(20);
    restart.setFillColor(sf::Color::White);
    restart.setPosition({ 260, 190 });

    window.draw(text);
    window.draw(restart);
}
bool pelletsLeft()
{
    for (int r = 0; r < map.size(); r++)
    {
        for (int c = 0; c < map[r].size(); c++)
        {
            if (map[r][c] == '.')
                return true;
        }
    }

    return false;
}
int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    sf::RenderWindow window(sf::VideoMode({ 896, 352 }), "Pac-Man");
    window.setFramerateLimit(60);

    GameState state = MENU;

    Player player(1, 1);
    vector<unique_ptr<Ghost>> ghosts;
    resetGame(player, ghosts);

    NetworkServer network;
    network.start();

    sf::Clock playerClock;
    sf::Clock ghostClock;

    float playerDelay = 0.18f;
    float ghostDelay = 0.35f;

    while (window.isOpen())
    {
        while (const optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
            window.close();

        if (state == MENU)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter))
            {
                resetGame(player, ghosts);
                state = PLAYING;
            }
        }
        else if (state == GAME_OVER || state == WIN)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter))
            {
                resetGame(player, ghosts);
                state = PLAYING;
            }
        }
        else if (state == PLAYING)
        {
            if (playerClock.getElapsedTime().asSeconds() >= playerDelay)
            {
                int newR = player.getRow();
                int newC = player.getCol();

                string cmd = network.getCommand();

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) || cmd == "UP") newR--;
                else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) || cmd == "DOWN") newR++;
                else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || cmd == "LEFT") newC--;
                else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || cmd == "RIGHT") newC++;

                if (!isWall(newR, newC))
                    player.setPosition(newR, newC);

                if (map[player.getRow()][player.getCol()] == '.')
                {
                    map[player.getRow()][player.getCol()] = ' ';

                    if (!pelletsLeft())
                        state = WIN;
                }

                playerClock.restart();
            }

            if (ghostClock.getElapsedTime().asSeconds() >= ghostDelay)
            {
                for (auto& ghost : ghosts)
                    ghost->move(map, player.getRow(), player.getCol());

                ghostClock.restart();
            }

            if (checkCollision(player, ghosts))
                state = GAME_OVER;
        }

        window.clear(sf::Color::Black);

        if (state == MENU) drawMenu(window);
        else if (state == PLAYING)
        {
            drawMap(window);
            player.draw(window);
            for (auto& g : ghosts) g->draw(window);
        }
        else if (state == GAME_OVER) drawGameOver(window);
        else if (state == WIN)  drawWinScreen(window);

        window.display();
    }

    network.stop();
    return 0;
}