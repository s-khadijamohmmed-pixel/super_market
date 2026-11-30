#ifndef INVENTORYMANAGER_H
#define INVENTORYMANAGER_H

#include "Product.h"
#include "DynamicArray.h"

class InventoryManager
{
private:
    DynamicArray<Product*> products;

    // Binary Search
    int searchByID(int id)
    {
        int left = 0;
        int right = products.getSize() - 1;

        while (left <= right)
        {
            int mid = left + (right - left) / 2;

            int currentID = products.get(mid)->getProductID();

            if (currentID == id)
                return mid;

            else if (currentID < id)
                left = mid + 1;

            else
                right = mid - 1;
        }

        return -1;
    }

public:

    // Add Product
    bool addProduct(Product* newProduct)
    {
        if (newProduct == nullptr)
            return false;

        int id = newProduct->getProductID();

        // Check if ID already exists
        if (searchByID(id) != -1)
            return false;

        // Find correct position
        int position = 0;

        while (position < products.getSize() &&
               products.get(position)->getProductID() < id)
        {
            position++;
        }

        // Add at the end
        products.add(newProduct);

        // Shift elements
        for (int i = products.getSize() - 1; i > position; i--)
        {
            products.get(i) = products.get(i - 1);
        }

        products.get(position) = newProduct;

        return true;
    }

    // Remove Product
    bool removeProduct(int id)
    {
        int index = searchByID(id);

        if (index == -1)
            return false;

        delete products.get(index);

        products.removeAt(index);

        return true;
    }

    // Destructor
    ~InventoryManager()
    {
        for (int i = 0; i < products.getSize(); i++)
        {
            delete products.get(i);
        }
    }
};

#endif
