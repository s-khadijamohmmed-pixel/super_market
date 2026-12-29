#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include "counter code .h"

// ============================================================
// Helper: Color based on CounterStatus
// ============================================================
sf::Color getStatusColor(CounterStatus status) {
    switch (status) {
        case CounterStatus::AVAILABLE: return sf::Color(46, 204, 113);  // Green
        case CounterStatus::BUSY:      return sf::Color(52, 152, 219);  // Blue
        case CounterStatus::ON_BREAK:  return sf::Color(243, 156, 18);  // Orange
        case CounterStatus::CLOSED:    return sf::Color(127, 140, 141); // Gray
    }
    return sf::Color::White;
}

std::string getStatusText(CounterStatus status) {
    switch (status) {
        case CounterStatus::AVAILABLE: return "AVAILABLE";
        case CounterStatus::BUSY:      return "BUSY";
        case CounterStatus::ON_BREAK:  return "ON BREAK";
        case CounterStatus::CLOSED:    return "CLOSED";
    }
    return "";
}

// ============================================================
// Draw a simple 2D cartoon person (head + body)
// ============================================================
void drawPerson(sf::RenderWindow& window, float x, float y, sf::Color bodyColor, int id, sf::Font* font) {
    // Body
    sf::RectangleShape body(sf::Vector2f(24.f, 26.f));
    body.setPosition(x - 12.f, y);
    body.setFillColor(bodyColor);
    body.setOutlineThickness(1.5f);
    body.setOutlineColor(sf::Color::White);
    window.draw(body);

    // Head
    sf::CircleShape head(10.f);
    head.setPosition(x - 10.f, y - 20.f);
    head.setFillColor(sf::Color(255, 224, 189));
    head.setOutlineThickness(1.5f);
    head.setOutlineColor(sf::Color::Black);
    window.draw(head);

    // Customer ID text on body
    if (font) {
        sf::Text txt;
        txt.setFont(*font);
        txt.setString(std::to_string(id));
        txt.setCharacterSize(12);
        txt.setFillColor(sf::Color::White);
        txt.setPosition(x - 7.f, y + 5.f);
        window.draw(txt);
    }
}

// ============================================================
// Main Simulation & GUI
// ============================================================
int main() {
    sf::RenderWindow window(sf::VideoMode(1100, 680), "Counter Queue Game (C++ / SFML)");
    window.setFramerateLimit(60);

    // Try loading a font (optional; works even if font fails to load)
    sf::Font font;
    bool hasFont = font.loadFromFile("arial.ttf") ||
                   font.loadFromFile("C:/Windows/Fonts/arial.ttf") ||
                   font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");

    // Initialize Counters using your Counter class
    std::vector<Counter*> counters;
    counters.push_back(new Counter(1, CounterType::REGULAR, 1, 0, 3, 3));
    counters.push_back(new Counter(2, CounterType::EXPRESS, 2, 0, 4, 2));
    counters.push_back(new Counter(3, CounterType::REGULAR, 1, 4, 2, 3)); // opens at t=4

    std::vector<Customer*> allCustomers; // for cleanup
    int currentTime = 0;
    int nextCustId = 1;
    int totalServed = 0;
    bool autoPlay = false;
    sf::Clock tickClock;

    auto spawnCustomer = [&](CounterType preferredType) {
        Customer* cust = new Customer();
        cust->id = nextCustId++;
        cust->arrivalTime = currentTime;
        int dur = (preferredType == CounterType::EXPRESS) ? 2 : 4;
        cust->finishTime = -1;
        cust->counterid = -1;
        allCustomers.push_back(cust);

        // Pick best open counter using Counter::getLoad()
        Counter* best = nullptr;
        for (Counter* c : counters) {
            if (c->getStatus() == CounterStatus::CLOSED) continue;
            if (c->getType() == preferredType) {
                if (!best || c->getLoad() < best->getLoad()) best = c;
            }
        }
        if (!best) {
            for (Counter* c : counters) {
                if (c->getStatus() == CounterStatus::CLOSED) continue;
                if (!best || c->getLoad() < best->getLoad()) best = c;
            }
        }

        if (best) {
            if (best->isAvailable()) {
                cust->finishTime = currentTime + std::max(1, dur / best->getServiceSpeed());
                best->assignCustomer(cust);
            } else {
                best->addCustomerToQueue(cust);
            }
        }
    };

    auto stepSimulation = [&]() {
        currentTime++;
        for (Counter* c : counters) {
            c->checkOpen(currentTime);
            c->checkBreakEnd(currentTime);

            if (c->isBusy() && c->getCurrentCustomer()->finishTime <= currentTime) {
                Customer* done = c->releaseCurrentCustomer(currentTime);
                if (done) totalServed++;
            }

            if (c->isAvailable() && c->hasWaitingCustomers()) {
                Customer* next = c->getNextCustomerFromQueue();
                if (next) {
                    int dur = (c->getType() == CounterType::EXPRESS) ? 2 : 4;
                    next->finishTime = currentTime + std::max(1, dur / c->getServiceSpeed());
                    c->assignCustomer(next);
                }
            }

            if (c->getStatus() == CounterStatus::BUSY) c->incrementBusyTime(1);
            else if (c->getStatus() == CounterStatus::AVAILABLE) c->incrementIdleTime(1);
        }
    };

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Space) {
                    stepSimulation();
                } else if (event.key.code == sf::Keyboard::R) {
                    spawnCustomer(CounterType::REGULAR);
                } else if (event.key.code == sf::Keyboard::E) {
                    spawnCustomer(CounterType::EXPRESS);
                } else if (event.key.code == sf::Keyboard::P) {
                    autoPlay = !autoPlay;
                }
            }
        }

        if (autoPlay && tickClock.getElapsedTime().asSeconds() >= 1.2f) {
            stepSimulation();
            tickClock.restart();
        }

        // ======================== RENDER ========================
        window.clear(sf::Color(20, 28, 44));

        // Top HUD bar
        sf::RectangleShape hud(sf::Vector2f(1100.f, 70.f));
        hud.setFillColor(sf::Color(30, 41, 59));
        window.draw(hud);

        if (hasFont) {
            std::ostringstream oss;
            oss << "Time (t): " << currentTime
                << "   |   Served: " << totalServed
                << "   |   AutoPlay (P): " << (autoPlay ? "ON" : "OFF")
                << "   |   [Space]: t+1   [R]: Regular   [E]: Express";
            sf::Text hudText(oss.str(), font, 18);
            hudText.setFillColor(sf::Color(251, 191, 36));
            hudText.setPosition(25.f, 22.f);
            window.draw(hudText);
        }

        // Draw Counters
        float startX = 60.f;
        float gap = 330.f;
        for (size_t i = 0; i < counters.size(); ++i) {
            Counter* c = counters[i];
            float cx = startX + i * gap;
            float cy = 120.f;

            // Counter Card Background
            sf::RectangleShape card(sf::Vector2f(290.f, 480.f));
            card.setPosition(cx, cy);
            card.setFillColor(sf::Color(30, 41, 59));
            card.setOutlineThickness(3.f);
            card.setOutlineColor(getStatusColor(c->getStatus()));
            window.draw(card);

            // Status Banner
            sf::RectangleShape banner(sf::Vector2f(290.f, 50.f));
            banner.setPosition(cx, cy);
            banner.setFillColor(getStatusColor(c->getStatus()));
            window.draw(banner);

            if (hasFont) {
                std::string title = "Counter " + std::to_string(c->getId()) +
                    (c->getType() == CounterType::EXPRESS ? " (EXPRESS)" : " (REGULAR)");
                sf::Text tTitle(title, font, 18);
                tTitle.setFillColor(sf::Color::Black);
                tTitle.setPosition(cx + 15.f, cy + 12.f);
                window.draw(tTitle);

                std::string info = "Status: " + getStatusText(c->getStatus()) +
                    "\nLoad: " + std::to_string(c->getLoad()) +
                    "  |  Queue: " + std::to_string(c->getQueueSize()) +
                    "\nServed: " + std::to_string(c->getTotalCustomersServed()) +
                    "  |  Busy: " + std::to_string(c->getTotalBusyTime());
                if (c->getStatus() == CounterStatus::CLOSED)
                    info += "\nOpens at t=" + std::to_string(c->getOpenTime());
                else if (c->getStatus() == CounterStatus::ON_BREAK)
                    info += "\nBreak ends t=" + std::to_string(c->getBreakEndTime());

                sf::Text tInfo(info, font, 15);
                tInfo.setFillColor(sf::Color::White);
                tInfo.setPosition(cx + 15.f, cy + 65.f);
                window.draw(tInfo);
            }

            // Desk
            sf::RectangleShape desk(sf::Vector2f(200.f, 22.f));
            desk.setPosition(cx + 45.f, cy + 200.f);
            desk.setFillColor(sf::Color(148, 163, 184));
            window.draw(desk);

            // Clerk behind desk
            if (c->getStatus() != CounterStatus::CLOSED) {
                sf::Color clerkColor = (c->getStatus() == CounterStatus::ON_BREAK)
                    ? sf::Color(243, 156, 18) : sf::Color(16, 185, 129);
                drawPerson(window, cx + 145.f, cy + 174.f, clerkColor, c->getId(), hasFont ? &font : nullptr);
            }

            // Current Customer in front of desk
            if (c->isBusy() && c->getCurrentCustomer() != nullptr) {
                drawPerson(window, cx + 145.f, cy + 255.f, sf::Color(59, 130, 246),
                           c->getCurrentCustomer()->id, hasFont ? &font : nullptr);
            }

            // Queue visualization (shows boxes/people up to queue size)
            int qSize = c->getQueueSize();
            for (int q = 0; q < qSize && q < 6; ++q) {
                float qx = cx + 55.f + (q % 3) * 70.f;
                float qy = cy + 335.f + (q / 3) * 65.f;
                drawPerson(window, qx, qy, sf::Color(168, 85, 247), q + 1, hasFont ? &font : nullptr);
            }
        }

        window.display();
    }

    // Cleanup
    for (Counter* c : counters) delete c;
    for (Customer* cust : allCustomers) delete cust;
    return 0;
}
