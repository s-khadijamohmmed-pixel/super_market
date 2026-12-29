
#include "GUI.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

GUI::GUI(SimulationControls controls)
    : sim(std::move(controls)),
      window(sf::VideoMode({1000u, 650u}), "Supermarket Rush")
{
    window.setFramerateLimit(60);

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        throw std::runtime_error("Could not load font");
}

void GUI::run()
{
    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        handleEvents();
        update(dt);
        draw();
    }
}

void GUI::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Space)
                togglePlay();

            if (key->code == sf::Keyboard::Key::Right)
                stepOnce();

            if (key->code == sf::Keyboard::Key::Up)
                changeSpeed(2.f);

            if (key->code == sf::Keyboard::Key::Down)
                changeSpeed(0.5f);

            if (key->code == sf::Keyboard::Key::Escape)
                window.close();
        }

        if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>())
        {
            if (mouse->button != sf::Mouse::Button::Left)
                continue;

            sf::Vector2f position = window.mapPixelToCoords(mouse->position);

            if (playBtn.contains(position))
                togglePlay();

            if (stepBtn.contains(position))
                stepOnce();

            if (slowBtn.contains(position))
                changeSpeed(0.5f);

            if (fastBtn.contains(position))
                changeSpeed(2.f);
        }
    }
}

void GUI::togglePlay()
{
    if (!sim.finished())
        playing = !playing;

    timer = 0.f;
}

void GUI::stepOnce()
{
    playing = false;

    if (!sim.finished())
        sim.step();
}

void GUI::changeSpeed(float factor)
{
    speed = std::clamp(speed * factor, 0.25f, 8.f);
}

void GUI::update(float dt)
{
    if (!playing)
        return;

    timer += dt;

    if (timer >= 1.f / speed)
    {
        timer = 0.f;

        if (!sim.finished())
            sim.step();

        if (sim.finished())
            playing = false;
    }
}

void GUI::drawBox(const sf::FloatRect& r, sf::Color color)
{
    sf::RectangleShape box(r.size);
    box.setPosition(r.position);
    box.setFillColor(color);

    window.draw(box);
}

void GUI::drawText(const std::string& s, sf::Vector2f pos, unsigned size)
{
    sf::Text text(font, s, size);
    text.setPosition(pos);
    text.setFillColor(sf::Color::White);

    window.draw(text);
}

void GUI::draw()
{
    sf::Color background(22, 27, 38);
    sf::Color panel(40, 48, 66);
    sf::Color button(52, 110, 200);

    window.clear(background);

    drawText("SUPERMARKET RUSH", {20.f, 12.f}, 27);

    drawBox({{20.f, 55.f}, {960.f, 45.f}}, panel);

    if (sim.getStatistics)
    {
        CustomerStats stats = sim.getStatistics();

        std::string information =
            "Customers: " + std::to_string(stats.total) +
            "     Waiting: " + std::to_string(
                sim.getWaitingCustomers ? sim.getWaitingCustomers() : 0) +
            "     In Service: " + std::to_string(
                sim.getInServiceCustomers ? sim.getInServiceCustomers() : 0) +
            "     Done: " + std::to_string(stats.served) +
            "     Revenue: " + std::to_string(
                sim.getTotalRevenue ? sim.getTotalRevenue() : 0);

        drawText(information, {32.f, 68.f}, 15);
    }

    if (sim.getCounters && sim.getExpressQueue)
    {
        counterPanel.draw(
            window,
            font,
            sim.getCounters(),
            sim.getExpressQueue()
        );
    }

    if (sim.getInventory)
    {
        inventoryPanel.draw(
            window,
            font,
            sim.getInventory()
        );
    }

    if (sim.getTransactions)
    {
        transactionPanel.draw(
            window,
            font,
            sim.getTransactions()
        );
    }

    if (sim.getStatistics &&
        sim.getWaitingCustomers &&
        sim.getInServiceCustomers &&
        sim.getTotalRevenue)
    {
        statisticsPanel.draw(
            window,
            font,
            sim.getStatistics(),
            sim.getWaitingCustomers(),
            sim.getInServiceCustomers(),
            sim.getTotalRevenue()
        );
    }

    drawText("LEGEND", {20.f, 550.f}, 13);

    drawBox({{85.f, 553.f}, {12.f, 12.f}}, sf::Color(45, 160, 100));
    drawText("Free", {103.f, 550.f}, 12);

    drawBox({{155.f, 553.f}, {12.f, 12.f}}, sf::Color(220, 150, 45));
    drawText("Busy", {173.f, 550.f}, 12);

    drawBox({{230.f, 553.f}, {12.f, 12.f}}, sf::Color(160, 90, 190));
    drawText("Break", {248.f, 550.f}, 12);

    drawBox({{310.f, 553.f}, {12.f, 12.f}}, sf::Color(100, 105, 115));
    drawText("Closed", {328.f, 550.f}, 12);

    drawBox({{400.f, 553.f}, {12.f, 12.f}}, sf::Color(100, 190, 240));
    drawText("Regular", {418.f, 550.f}, 12);

    drawBox({{490.f, 553.f}, {12.f, 12.f}}, sf::Color(230, 100, 120));
    drawText("Express", {508.f, 550.f}, 12);

    drawBox(playBtn, button);
    drawBox(stepBtn, button);
    drawBox(slowBtn, button);
    drawBox(fastBtn, button);

    drawText(playing ? "Pause" : "Play", {60.f, 592.f}, 17);
    drawText("Step", {208.f, 592.f}, 17);
    drawText("-", {349.f, 592.f}, 20);
    drawText("+", {528.f, 592.f}, 20);

    drawText(
        std::to_string(speed).substr(0, 4) + " steps/s",
        {393.f, 592.f},
        14
    );

    if (sim.status)
        drawText(sim.status(), {580.f, 592.f}, 12);

    window.display();
}
