
#ifndef TRANSACTION_PANEL_H
#define TRANSACTION_PANEL_H

#include <SFML/Graphics.hpp>
#include "DynamicArray.h"

// BONUS CHANGE:
// Forward declaration to avoid including transaction.cpp here.
class Transaction;

class TransactionPanel
{
public:

    // BONUS CHANGE:
    // Draws the transaction history inside the SFML window.
    void draw(
        sf::RenderWindow& window,
        sf::Font& font,
        DynamicArray<Transaction*>& transactions
    );
};

#endif
