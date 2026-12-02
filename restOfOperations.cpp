class restProductOperations
{
public:
    void updateProduct(int productID, int newPrice, int newStock);

    void restockProduct(int productID, int quantity);

    void sortProductsByPrice();

    void sortProductsByStock();
};