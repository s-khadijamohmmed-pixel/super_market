
#ifndef GUI_H
#define GUI_H

#include <SFML/Graphics.hpp>
#include <functional>
#include <string>

#include "DynamicArray.h"
#include "CustomerStats.h"
#include "TransactionPanel.h"
#include "StatisticsPanel.h"
#include "CounterPanel.h"
#include "InventoryPanel.h"
#include "InventoryManager.h"
#include "PriorityQueue.h"
#include "counter code .h"

struct SimulationControls
{
    std::function<void()> step;
    std::function<bool()> finished;
    std::function<std::string()> status;

    std::function<DynamicArray<Transaction*>& ()> getTransactions;
    std::function<CustomerStats()> getStatistics;
    std::function<int()> getWaitingCustomers;
    std::function<int()> getInServiceCustomers;
    std::function<double()> getTotalRevenue;

    std::function<DynamicArray<Counter*>& ()> getCounters;
    std::function<PriorityQueue<Customer>& ()> getExpressQueue;
    std::function<InventoryManager& ()> getInventory;
};

class GUI
{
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
    void drawLegend();
    void drawTopBar();

    SimulationControls sim;

    CounterPanel counterPanel;
    InventoryPanel inventoryPanel;
    TransactionPanel transactionPanel;
    StatisticsPanel statisticsPanel;

    sf::RenderWindow window;
    sf::Font font;

    bool playing = false;
    float speed = 1.f;
    float timer = 0.f;

    const sf::FloatRect playBtn{{20.f, 580.f}, {130.f, 48.f}};
    const sf::FloatRect stepBtn{{165.f, 580.f}, {130.f, 48.f}};
    const sf::FloatRect slowBtn{{330.f, 580.f}, {48.f, 48.f}};
    const sf::FloatRect fastBtn{{510.f, 580.f}, {48.f, 48.f}};
};

#endif
