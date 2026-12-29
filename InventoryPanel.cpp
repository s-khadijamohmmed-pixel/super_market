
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

    int stock = product->getStock();

    sf::Color stockColor = sf::Color(65, 180, 110);

    if (stock == 0)
        stockColor = sf::Color(220, 75, 75);
    else if (stock <= 5)
        stockColor = sf::Color(230, 155, 50);

    drawText(window, font, product->getName(),
        {x, y}, 12, sf::Color::White);

    drawText(window, font,
        std::to_string(product->getPrice()),
        {x + 150.f, y}, 12, sf::Color(100, 190, 240));

    drawText(window, font,
        std::to_string(stock),
        {x + 220.f, y}, 12, stockColor);

    sf::RectangleShape background({240.f, 5.f});
    background.setPosition({x, y + 20.f});
    background.setFillColor(sf::Color(65, 70, 82));
    window.draw(background);

    float barWidth = stock > 50 ? 240.f : stock * 4.8f;

    sf::RectangleShape bar({barWidth, 5.f});
    bar.setPosition({x, y + 20.f});
    bar.setFillColor(stockColor);
    window.draw(bar);
}

void InventoryPanel::draw(
    sf::RenderWindow& window,
    sf::Font& font,
    InventoryManager& inventory)
{
    float x = 635.f;
    float y = 105.f;
    float width = 340.f;
    float height = 410.f;

    sf::RectangleShape panel({width, height});
    panel.setPosition({x, y});
    panel.setFillColor(sf::Color(35, 43, 58));
    panel.setOutlineColor(sf::Color(80, 150, 220));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    drawText(window, font, "INVENTORY",
        {x + 15.f, y + 15.f}, 19, sf::Color::White);

    drawText(window, font, "Product",
        {x + 15.f, y + 50.f}, 12, sf::Color(170, 180, 195));

    drawText(window, font, "Price",
        {x + 165.f, y + 50.f}, 12, sf::Color(170, 180, 195));

    drawText(window, font, "Stock",
        {x + 235.f, y + 50.f}, 12, sf::Color(170, 180, 195));

    int visible = inventory.getSize();

    if (visible > 13)
        visible = 13;

    float productY = y + 78.f;

    for (int i = 0; i < visible; i++)
    {
        drawProduct(
            window,
            font,
            inventory.getProduct(i),
            x + 15.f,
            productY
        );

        productY += 25.f;
    }

    if (inventory.getSize() == 0)
    {
        drawText(window, font, "No products available",
            {x + 15.f, productY}, 13,
            sf::Color(160, 170, 185));
    }
    else if (inventory.getSize() > visible)
    {
        drawText(window, font, "More products not displayed",
            {x + 15.f, y + height - 22.f}, 11,
            sf::Color(160, 170, 185));
    }
}
