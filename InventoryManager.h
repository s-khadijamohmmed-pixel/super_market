
#ifndef INVENTORYMANAGER_H
#define INVENTORYMANAGER_H

#include "Product.h"
#include "DynamicArray.h"

class InventoryManager
{
private:
    DynamicArray<Product*> products;

    int searchByID(int id);

public:
    bool addProduct(Product* newProduct);
    bool removeProduct(int id);

    void updateProduct(int productID, int newPrice, int newStock);
    void restockProduct(int productID, int quantity);

    Product* findProduct(int id);
    Product* findProductByName(string name);

    int getSize();
    Product* getProduct(int index);

    
    bool getSortedProducts(
        DynamicArray<Product*>& sorted,
        char sortKey,
        char sortOrder
    );

    ~InventoryManager();
};

#endif
