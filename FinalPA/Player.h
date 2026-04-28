#pragma once
#include "Character.h"



class Player : public Character
{
public:
    Player(int r, int c) : Character(r, c) {}

    void draw(sf::RenderWindow& window) override
    {
        sf::CircleShape shape(16);
        shape.setPosition(sf::Vector2f(col * 32, row * 32));
        shape.setFillColor(sf::Color::Yellow);
        window.draw(shape);
    }  
};