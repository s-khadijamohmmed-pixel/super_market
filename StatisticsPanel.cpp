
#include "StatisticsPanel.h"
#include <sstream>
#include <iomanip>

void StatisticsPanel::draw(
    sf::RenderWindow& window,
    sf::Font& font,
    const CustomerStats& stats,
    int waitingCustomers,
    int inServiceCustomers,
    double totalRevenue)
{
    sf::RectangleShape panel({950.f, 42.f});
    panel.setPosition({25.f, 55.f});
    panel.setFillColor(sf::Color(40, 48, 66));
    panel.setOutlineColor(sf::Color(75, 90, 110));
    panel.setOutlineThickness(1.f);
    window.draw(panel);

    std::ostringstream revenue;
    revenue << std::fixed << std::setprecision(2) << totalRevenue;

    std::string values =
        "Total: " + std::to_string(stats.total) +
        "     Waiting: " + std::to_string(waitingCustomers) +
        "     Serving: " + std::to_string(inServiceCustomers) +
        "     Completed: " + std::to_string(stats.served) +
        "     Unserved: " + std::to_string(stats.unserved) +
        "     Revenue: " + revenue.str();

    sf::Text text(font, values, 13);
    text.setPosition({38.f, 67.f});
    text.setFillColor(sf::Color::White);
    window.draw(text);
}
