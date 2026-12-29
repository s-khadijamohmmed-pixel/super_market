
#ifndef COUNTER_PANEL_H
#define COUNTER_PANEL_H

#include <SFML/Graphics.hpp>
#include <string>
#include "counter code .h"
#include "PriorityQueue.h"
#include "DynamicArray.h"

class CounterPanel
{
public:
    void draw(
        sf::RenderWindow& window,
        sf::Font& font,
        DynamicArray<Counter*>& counters,
        PriorityQueue<Customer>& expressQueue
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

    void drawCounter(
        sf::RenderWindow& window,
        sf::Font& font,
        Counter* counter,
        float x,
        float y,
        float width,
        float height
    );
};

#endif
