
class TransactionLine
{
private:

    int productID;
    int acceptedQuantity;
    double unitPrice;

public:

    TransactionLine()
    {
        productID = 0;
        acceptedQuantity = 0;
        unitPrice = 0;
    }

    TransactionLine(int id, int quantity, double price)
    {
        productID = id;
        acceptedQuantity = quantity;
        unitPrice = price;
    }

    int getProductID()
    {
        return productID;
    }

    int getAcceptedQuantity()
    {
        return acceptedQuantity;
    }

    double getUnitPrice()
    {
        return unitPrice;
    }

    double getSubtotal()
    {
        return acceptedQuantity * unitPrice;
    }
};
