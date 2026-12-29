
#include "TransactionPanel.h"
#include "transaction.cpp"
#include <sstream>
#include <iomanip>

void TransactionPanel::draw(
    sf::RenderWindow& window,
    sf::Font& font,
    DynamicArray<Transaction*>& transactions)
{
    float x = 635.f;
    float y = 530.f;

    sf::RectangleShape panel({340.f, 100.f});
    panel.setPosition({x, y});
    panel.setFillColor(sf::Color(35, 43, 58));
    panel.setOutlineColor(sf::Color(80, 150, 220));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    sf::Text title(font, "RECENT TRANSACTIONS", 15);
    title.setPosition({x + 12.f, y + 8.f});
    title.setFillColor(sf::Color::White);
    window.draw(title);

    int shown = 0;

    for (int i = transactions.getSize() - 1;
         i >= 0 && shown < 3; i--)
    {
        Transaction* t = transactions.get(i);

        if (t == nullptr)
            continue;

        std::ostringstream info;

        info << "T" << t->getTransactionNumber()
             << "  Customer " << t->getCustomerID()
             << "  Counter " << t->getCounterID()
             << "  Bill: " << std::fixed << std::setprecision(2)
             << t->getBillTotal();

        sf::Text details(font, info.str(), 11);
        details.setPosition({x + 12.f, y + 34.f + shown * 19.f});

        if (t->isUndone())
            details.setFillColor(sf::Color(230, 100, 100));
        else
            details.setFillColor(sf::Color(120, 210, 150));

        window.draw(details);

        shown++;
    }

    if (shown == 0)
    {
        sf::Text empty(font, "No transactions yet", 12);
        empty.setPosition({x + 12.f, y + 38.f});
        empty.setFillColor(sf::Color(160, 170, 185));
        window.draw(empty);
    }
}
