
#ifndef INVENTORY_PANEL_H
#define INVENTORY_PANEL_H

#include <SFML/Graphics.hpp>
#include <string>
#include "InventoryManager.h"

class InventoryPanel
{
public:
    void draw(
        sf::RenderWindow& window,
        sf::Font& font,
        InventoryManager& inventory
    );

private:
    void drawText(
        sf::RenderWindow& window,
        sf::Font& font,
        const std::string& text,
        sf::Vector2f position,
        unsigned int size,
        sf::Color color
    );

    void drawProduct(
        sf::RenderWindow& window,
        sf::Font& font,
        Product* product,
        float x,
        float y
    );
};

#endif
