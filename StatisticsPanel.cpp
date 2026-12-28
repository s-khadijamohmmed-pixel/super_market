
#include "StatisticsPanel.h"
#include <sstream>
#include <string>

using namespace std;

// BONUS CHANGE:
// Displays the main simulation statistics.
void StatisticsPanel::draw(
    sf::RenderWindow& window,
    sf::Font& font,
    const CustomerStats& stats,
    int waitingCustomers,
    int inServiceCustomers,
    double totalRevenue)
{
    sf::Text title(font, "SIMULATION STATISTICS", 18);
    title.setPosition({ 695.f, 75.f });
    title.setFillColor(sf::Color::White);
    window.draw(title);

    ostringstream info;

    info << "Total Customers: " << stats.total
        << "\nWaiting: " << waitingCustomers
        << "\nIn Service: " << inServiceCustomers
        << "\nCompleted: " << stats.served
        << "\nUnserved: " << stats.unserved
        << "\nLeft: " << stats.left
        << "\n\nTotal Revenue: " << totalRevenue
        << "\nAverage Waiting: " << stats.avgWait
        << "\nAverage Service: " << stats.avgService
        << "\nAuto Escalated: " << stats.autoCount;

    sf::Text details(font, info.str(), 14);
    details.setPosition({ 695.f, 110.f });
    details.setFillColor(sf::Color::White);

    window.draw(details);
}
