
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

    sf::Color statusColor;
    std::string statusText;

    if (counter->getStatus() == CounterStatus::AVAILABLE)
    {
        statusColor = sf::Color(45, 160, 100);
        statusText = "FREE";
    }
    else if (counter->getStatus() == CounterStatus::BUSY)
    {
        statusColor = sf::Color(220, 150, 45);

        Customer* customer = counter->getCurrentCustomer();

        if (customer != nullptr)
        {
            statusText = "Busy: C" + std::to_string(customer->id) +
                " until t=" + std::to_string(customer->finishTime);
        }
        else
        {
            statusText = "BUSY";
        }
    }
    else if (counter->getStatus() == CounterStatus::ON_BREAK)
    {
        statusColor = sf::Color(160, 90, 190);
        statusText = "Break until t=" +
            std::to_string(counter->getBreakEndTime());
    }
    else
    {
        statusColor = sf::Color(100, 105, 115);
        statusText = "NOT OPEN";
    }

    sf::RectangleShape box(sf::Vector2f(width, height));
    box.setPosition(sf::Vector2f(x, y));
    box.setFillColor(sf::Color(48, 57, 75));
    box.setOutlineColor(statusColor);
    box.setOutlineThickness(3.f);

    window.draw(box);

    std::string type;

    if (counter->getType() == CounterType::EXPRESS)
        type = "Express";
    else
        type = "Regular";

    drawText(
        window,
        font,
        "Counter " + std::to_string(counter->getId()) + " (" + type + ")",
        sf::Vector2f(x + 12.f, y + 10.f),
        17,
        sf::Color::White
    );

    drawText(
        window,
        font,
        statusText,
        sf::Vector2f(x + 12.f, y + 38.f),
        14,
        statusColor
    );

    float queueY = y + 72.f;

    drawText(
        window,
        font,
        "Waiting queue:",
        sf::Vector2f(x + 12.f, queueY),
        14,
        sf::Color(210, 215, 225)
    );

    queueY += 25.f;

    Queue<Customer>& queue = counter->getWaitingQueue();

    if (queue.getSize() == 0)
    {
        drawText(
            window,
            font,
            "Empty",
            sf::Vector2f(x + 12.f, queueY),
            13,
            sf::Color(150, 160, 175)
        );
    }
    else
    {
        for (int i = 0; i < queue.getSize(); i++)
        {
            Customer* customer = queue.getAt(i);

            if (customer == nullptr)
                continue;

            std::string customerText =
                "C" + std::to_string(customer->id) +
                " (" + std::to_string(customer->cart.totalItems) +
                " items)";

            drawText(
                window,
                font,
                customerText,
                sf::Vector2f(x + 12.f, queueY),
                13,
                sf::Color(100, 190, 240)
            );

            queueY += 19.f;
        }
    }
}

void CounterPanel::draw(
    sf::RenderWindow& window,
    sf::Font& font,
    DynamicArray<Counter*>& counters,
    PriorityQueue<Customer>& expressQueue)
{
    drawText(
        window,
        font,
        "CHECKOUT COUNTERS",
        sf::Vector2f(35.f, 75.f),
        20,
        sf::Color::White
    );

    float startX = 35.f;
    float startY = 110.f;

    float width = 295.f;
    float height = 165.f;
    float gapX = 15.f;
    float gapY = 15.f;

    for (int i = 0; i < counters.getSize(); i++)
    {
        int row = i / 2;
        int col = i % 2;

        float x = startX + col * (width + gapX);
        float y = startY + row * (height + gapY);

        drawCounter(
            window,
            font,
            counters.get(i),
            x,
            y,
            width,
            height
        );
    }

    int rows = (counters.getSize() + 1) / 2;

    float expressY = startY + rows * (height + gapY) + 5.f;

    sf::RectangleShape expressBox(
        sf::Vector2f(605.f, 100.f)
    );

    expressBox.setPosition(sf::Vector2f(35.f, expressY));
    expressBox.setFillColor(sf::Color(48, 57, 75));
    expressBox.setOutlineColor(sf::Color(80, 150, 220));
    expressBox.setOutlineThickness(2.f);

    window.draw(expressBox);

    drawText(
        window,
        font,
        "EXPRESS PRIORITY QUEUE",
        sf::Vector2f(48.f, expressY + 10.f),
        17,
        sf::Color(100, 190, 240)
    );

    if (expressQueue.getSize() == 0)
    {
        drawText(
            window,
            font,
            "Empty",
            sf::Vector2f(48.f, expressY + 43.f),
            14,
            sf::Color(160, 170, 185)
        );
    }
    else
    {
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

        float x = 48.f;
        float y = expressY + 43.f;

        for (int i = 0; i < sorted.getSize(); i++)
        {
            Customer* customer = sorted.get(i);

            if (customer == nullptr)
                continue;

            std::string customerText =
                "C" + std::to_string(customer->id) +
                " (" + std::to_string(customer->cart.totalItems) +
                " items)";

            drawText(
                window,
                font,
                customerText,
                sf::Vector2f(x, y),
                13,
                sf::Color(100, 190, 240)
            );

            x += 135.f;

            if (x > 520.f)
            {
                x = 48.f;
                y += 20.f;
            }
        }
    }
}
