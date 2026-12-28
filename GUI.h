#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <string>
// BONUS CHANGE:
#include "DynamicArray.h"
#include "CustomerStats.h"

// BONUS CHANGE:
#include "TransactionPanel.h"
#include "StatisticsPanel.h"

// Connect these to Member 1's simulation (done in mainGUI.cpp)
struct SimulationControls {
    std::function<void()> step;            // advance ONE time step
    std::function<bool()> finished;        // true when nothing is left
    std::function<std::string()> status;   // text for the dashboard
    // BONUS CHANGE:
    std::function<DynamicArray<Transaction*>& ()> getTransactions;
    std::function<CustomerStats()> getStatistics;
    std::function<int()> getWaitingCustomers;
    std::function<int()> getInServiceCustomers;
    std::function<double()> getTotalRevenue;
};

class GUI {
public:
    explicit GUI(SimulationControls controls);
    void run();

private:
    void handleEvents();
    void update(float dt);
    void draw();
    void togglePlay();
    void stepOnce();
    void changeSpeed(float factor);
    void drawBox(const sf::FloatRect& r, sf::Color color);
    void drawText(const std::string& s, sf::Vector2f pos, unsigned size = 18);

    SimulationControls sim;
    // BONUS CHANGE:
    TransactionPanel transactionPanel;
    StatisticsPanel statisticsPanel;
    sf::RenderWindow window;
    sf::Font font;
    bool playing = false;
    float speed = 1.f;   // steps per second
    float timer = 0.f;

    const sf::FloatRect playBtn{{20.f, 580.f}, {130.f, 48.f}};
    const sf::FloatRect stepBtn{{165.f, 580.f}, {130.f, 48.f}};
    const sf::FloatRect slowBtn{{330.f, 580.f}, {48.f, 48.f}};
    const sf::FloatRect fastBtn{{510.f, 580.f}, {48.f, 48.f}};
};
