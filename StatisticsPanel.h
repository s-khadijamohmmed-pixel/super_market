
#ifndef STATISTICS_PANEL_H
#define STATISTICS_PANEL_H

#include <SFML/Graphics.hpp>
#include "CustomerStats.h"

// BONUS CHANGE:
// Displays the simulation statistics.
class StatisticsPanel
{
public:
    void draw(
        sf::RenderWindow& window,
        sf::Font& font,
        const CustomerStats& stats,
        int waitingCustomers,
        int inServiceCustomers,
        double totalRevenue
    );
};

#endif
