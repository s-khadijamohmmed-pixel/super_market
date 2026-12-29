
#include "InventoryPanel.h"
#include <string>

void InventoryPanel::drawText(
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

void InventoryPanel::drawProduct(
    sf::RenderWindow& window,
    sf::Font& font,
    Product* product,
    float x,
    float y)
{
    if (product == nullptr)
        return;

    drawText(
        window,
        font,
        product->getName(),
        sf::Vector2f(x, y),
        13,
        sf::Color::White
    );

    drawText(
        window,
        font,
        "$" + std::to_string(product->getPrice()),
        sf::Vector2f(x + 150.f, y),
        13,
        sf::Color(100, 190, 240)
    );

    drawText(
        window,
        font,
        std::to_string(product->getStock()),
        sf::Vector2f(x + 225.f, y),
        13,
        sf::Color(120, 210, 150)
    );
}

void InventoryPanel::draw(
    sf::RenderWindow& window,
    sf::Font& font,
    InventoryManager& inventory)
{
    float x = 665.f;
    float y = 75.f;
    float width = 300.f;
    float height = 465.f;

    sf::RectangleShape panel(sf::Vector2f(width, height));
    panel.setPosition(sf::Vector2f(x, y));
    panel.setFillColor(sf::Color(35, 43, 58));
    panel.setOutlineColor(sf::Color(80, 150, 220));
    panel.setOutlineThickness(2.f);

    window.draw(panel);

    drawText(
        window,
        font,
        "INVENTORY",
        sf::Vector2f(x + 15.f, y + 15.f),
        20,
        sf::Color::White
    );

    drawText(
        window,
        font,
        "Product",
        sf::Vector2f(x + 15.f, y + 55.f),
        13,
        sf::Color(170, 180, 195)
    );

    drawText(
        window,
        font,
        "Price",
        sf::Vector2f(x + 165.f, y + 55.f),
        13,
        sf::Color(170, 180, 195)
    );

    drawText(
        window,
        font,
        "Stock",
        sf::Vector2f(x + 235.f, y + 55.f),
        13,
        sf::Color(170, 180, 195)
    );

    sf::RectangleShape line(sf::Vector2f(270.f, 1.f));
    line.setPosition(sf::Vector2f(x + 15.f, y + 80.f));
    line.setFillColor(sf::Color(90, 100, 115));
    window.draw(line);

    int visibleProducts = inventory.getSize();

    if (visibleProducts > 15)
        visibleProducts = 15;

    float productY = y + 95.f;

    for (int i = 0; i < visibleProducts; i++)
    {
        drawProduct(
            window,
            font,
            inventory.getProduct(i),
            x + 15.f,
            productY
        );

        productY += 23.f;
    }

    if (inventory.getSize() == 0)
    {
        drawText(
            window,
            font,
            "No products available",
            sf::Vector2f(x + 15.f, productY),
            14,
            sf::Color(160, 170, 185)
        );
    }
    else if (inventory.getSize() > 15)
    {
        drawText(
            window,
            font,
            "More products not displayed",
            sf::Vector2f(x + 15.f, y + height - 25.f),
            12,
            sf::Color(160, 170, 185)
        );
    }
}
