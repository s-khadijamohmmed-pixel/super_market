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

    ~InventoryManager();
};

#endif
