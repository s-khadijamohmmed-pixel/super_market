
#include "TransactionPanel.h"
#include "transaction.cpp"
#include <sstream>
#include <string>

using namespace std;

// BONUS CHANGE:
// Draws the complete transaction history.
// Undone transactions are displayed with a different status.
void TransactionPanel::draw(
    sf::RenderWindow& window,
    sf::Font& font,
    DynamicArray<Transaction*>& transactions)
{
    sf::Text title(font, "TRANSACTION HISTORY", 18);
    title.setPosition({ 35.f, 75.f });
    title.setFillColor(sf::Color::White);
    window.draw(title);

    float y = 110.f;

    for (int i = transactions.getSize() - 1; i >= 0; i--)
    {
        Transaction* t = transactions.get(i);

        if (t == nullptr)
            continue;

        ostringstream info;

        info << "Transaction ID: " << t->getTransactionNumber()
            << "\nCustomer ID: " << t->getCustomerID()
            << "\nCounter ID: " << t->getCounterID()
            << "\nBill: " << t->getBillTotal();

        sf::Text transactionText(font, info.str(), 13);
        transactionText.setPosition({ 35.f, y });
        transactionText.setFillColor(sf::Color::White);
        window.draw(transactionText);

        y += 65.f;

        LinkedList<TransactionLine>& lines = t->getAcceptedLines();

        for (int j = 0; j < lines.getSize(); j++)
        {
            TransactionLine& line = lines.getAt(j);

            ostringstream productInfo;

            productInfo << "Product " << line.getProductID()
                << " x " << line.getAcceptedQuantity()
                << " = " << line.getSubtotal();

            sf::Text productText(font, productInfo.str(), 11);
            productText.setPosition({ 50.f, y });
            productText.setFillColor(sf::Color(200, 200, 200));
            window.draw(productText);

            y += 17.f;
        }

        sf::Text statusText(
            font,
            t->isUndone() ? "Status: UNDONE" : "Status: ACTIVE",
            12
        );

        statusText.setPosition({ 50.f, y });

        statusText.setFillColor(
            t->isUndone() ? sf::Color::Red : sf::Color::Green
        );

        window.draw(statusText);

        y += 35.f;

        if (y > 550.f)
            break;
    }
}
