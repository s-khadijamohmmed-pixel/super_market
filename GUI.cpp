#include "GUI.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

GUI::GUI(SimulationControls controls)
    : sim(std::move(controls)),
      window(sf::VideoMode({1000u, 650u}), "Supermarket Simulation")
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

            sf::Vector2f p = window.mapPixelToCoords(mouse->position);

            if (playBtn.contains(p))
                togglePlay();

            if (stepBtn.contains(p))
                stepOnce();

            if (slowBtn.contains(p))
                changeSpeed(0.5f);

            if (fastBtn.contains(p))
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
    const sf::Color panel(40, 48, 66);
    const sf::Color button(52, 110, 200);

    window.clear(sf::Color(22, 27, 38));

    drawText("Supermarket Simulation", {20.f, 15.f}, 28);

    drawBox({{20.f, 65.f}, {640.f, 495.f}}, panel);
    drawBox({{680.f, 65.f}, {300.f, 495.f}}, panel);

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

    for (const auto& r : {playBtn, stepBtn, slowBtn, fastBtn})
        drawBox(r, button);

    drawText(playing ? "Pause" : "Play", {60.f, 592.f});
    drawText("Step", {208.f, 592.f});
    drawText("-", {349.f, 592.f});
    drawText("+", {528.f, 592.f});

    std::string s = std::to_string(speed);

    drawText(s.substr(0, 4) + " steps/s", {393.f, 592.f});
    drawText("Space: play/pause   Right: step   Up/Down: speed",
        {580.f, 595.f}, 15);

    if (sim.status)
        drawText(sim.status(), {20.f, 535.f}, 14);

    window.display();
}
