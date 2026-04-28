#pragma once
#include <SFML/Graphics.hpp>
#define _WINSOCK_DEPRECATED_NO_WARNINGS
class Character
{
protected:
    int row;
    int col;

public:
    Character(int r, int c)
    {
        row = r;
        col = c;
    }

    virtual void draw(sf::RenderWindow& window) = 0;

    int getRow() const
    {
        return row;
    }

    int getCol() const
    {
        return col;
    }

    void setPosition(int r, int c)
    {
        row = r;
        col = c;
    }
};