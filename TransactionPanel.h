
#ifndef TRANSACTION_PANEL_H
#define TRANSACTION_PANEL_H

#include <SFML/Graphics.hpp>
#include "DynamicArray.h"

class Transaction;

class TransactionPanel
{
public:
    void draw(
        sf::RenderWindow& window,
        sf::Font& font,
        DynamicArray<Transaction*>& transactions
    );
};

#endif
