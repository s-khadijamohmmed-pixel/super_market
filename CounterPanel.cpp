
#include "CounterPanel.h"
#include <string>

void CounterPanel::drawText(
    sf::RenderWindow& window,
    sf::Font& font,
    const std::string& text,
    sf::Vector2f position,
    unsigned int size,
    sf::Color color)
{
    sf::Text t(font, text, size);
    t.setPosition(position);
    t.setFillColor(color);
    window.draw(t);
}

void CounterPanel::drawCounter(
    sf::RenderWindow& window,
    sf::Font& font,
    Counter* counter,
    float x,
    float y,
    float width,
    float height)
{
    if (counter == nullptr)
        return;

    sf::Color statusColor(100, 105, 115);
    std::string status = "CLOSED";

    if (counter->getStatus() == CounterStatus::AVAILABLE)
    {
        statusColor = sf::Color(45, 160, 100);
        status = "FREE";
    }
    else if (counter->getStatus() == CounterStatus::BUSY)
    {
        statusColor = sf::Color(220, 150, 45);
        status = "BUSY";
    }
    else if (counter->getStatus() == CounterStatus::ON_BREAK)
    {
        statusColor = sf::Color(160, 90, 190);
        status = "ON BREAK";
    }

    sf::RectangleShape box({width, height});
    box.setPosition({x, y});
    box.setFillColor(sf::Color(48, 57, 75));
    box.setOutlineColor(statusColor);
    box.setOutlineThickness(3.f);
    window.draw(box);

    std::string type =
        counter->getType() == CounterType::EXPRESS ?
        "EXPRESS" : "REGULAR";

    drawText(window, font,
        "Counter " + std::to_string(counter->getId()),
        {x + 10.f, y + 8.f}, 16, sf::Color::White);

    drawText(window, font, type,
        {x + 10.f, y + 32.f}, 12,
        sf::Color(100, 190, 240));

    drawText(window, font, status,
        {x + width - 90.f, y + 10.f}, 13, statusColor);

    float queueY = y + 58.f;

    if (counter->getStatus() == CounterStatus::BUSY)
    {
        Customer* current = counter->getCurrentCustomer();

        if (current != nullptr)
        {
            drawText(window, font,
                "Serving: C" + std::to_string(current->id),
                {x + 10.f, queueY}, 12, sf::Color::White);

            queueY += 21.f;

            drawText(window, font,
                "Finish time: " + std::to_string(current->finishTime),
                {x + 10.f, queueY}, 12, sf::Color(200, 205, 215));

            queueY += 21.f;
        }
    }

    Queue<Customer>& queue = counter->getWaitingQueue();

    drawText(window, font,
        "Waiting: " + std::to_string(queue.getSize()),
        {x + 10.f, queueY}, 12, sf::Color::White);

    queueY += 20.f;

    for (int i = 0; i < queue.getSize() && i < 2; i++)
    {
        Customer* customer = queue.getAt(i);

        if (customer == nullptr)
            continue;

        sf::Color customerColor =
            customer->originalType == EXPRESS ?
            sf::Color(230, 110, 130) :
            sf::Color(100, 190, 240);

        drawText(window, font,
            "C" + std::to_string(customer->id) +
            " - " + std::to_string(customer->cart.totalItems) +
            " items",
            {x + 10.f, queueY}, 11, customerColor);

        queueY += 17.f;
    }
}

void CounterPanel::draw(
    sf::RenderWindow& window,
    sf::Font& font,
    DynamicArray<Counter*>& counters,
    PriorityQueue<Customer>& expressQueue)
{
    drawText(window, font, "CHECKOUT COUNTERS",
        {25.f, 105.f}, 18, sf::Color::White);

    float startX = 25.f;
    float startY = 140.f;
    float width = 285.f;
    float height = 150.f;
    float gapX = 12.f;
    float gapY = 12.f;

    for (int i = 0; i < counters.getSize(); i++)
    {
        int row = i / 2;
        int col = i % 2;

        drawCounter(
            window,
            font,
            counters.get(i),
            startX + col * (width + gapX),
            startY + row * (height + gapY),
            width,
            height
        );
    }

    float expressY =
        startY + ((counters.getSize() + 1) / 2) * (height + gapY) + 5.f;

    sf::RectangleShape expressBox({582.f, 90.f});
    expressBox.setPosition({25.f, expressY});
    expressBox.setFillColor(sf::Color(48, 57, 75));
    expressBox.setOutlineColor(sf::Color(80, 150, 220));
    expressBox.setOutlineThickness(2.f);
    window.draw(expressBox);

    drawText(window, font, "EXPRESS PRIORITY QUEUE",
        {38.f, expressY + 10.f}, 15, sf::Color(100, 190, 240));

    if (expressQueue.getSize() == 0)
    {
        drawText(window, font, "Empty",
            {38.f, expressY + 42.f}, 12,
            sf::Color(160, 170, 185));
        return;
    }

    DynamicArray<Customer*> sorted;

    for (int i = 0; i < expressQueue.getSize(); i++)
        sorted.add(expressQueue.getAt(i));

    for (int i = 1; i < sorted.getSize(); i++)
    {
        Customer* key = sorted.get(i);
        int j = i - 1;

        while (j >= 0 &&
            key->hasHigherPriorityThan(*sorted.get(j)))
        {
            sorted.get(j + 1) = sorted.get(j);
            j--;
        }

        sorted.get(j + 1) = key;
    }

    float x = 38.f;
    float y = expressY + 42.f;

    for (int i = 0; i < sorted.getSize() && i < 8; i++)
    {
        Customer* customer = sorted.get(i);

        if (customer == nullptr)
            continue;

        drawText(window, font,
            "C" + std::to_string(customer->id) +
            " (" + std::to_string(customer->cart.totalItems) + ")",
            {x, y}, 12, sf::Color(230, 110, 130));

        x += 130.f;

        if (x > 480.f)
        {
            x = 38.f;
            y += 19.f;
        }
    }
}
