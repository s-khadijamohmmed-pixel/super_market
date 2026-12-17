
#include "InventoryManager.h"
#include <cctype>

int InventoryManager::searchByID(int id)
{
    int left = 0;
    int right = products.getSize() - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        int currentID = products.get(mid)->getProductID();

        if (currentID == id)
            return mid;

        if (currentID < id)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

bool InventoryManager::addProduct(Product* newProduct)
{
    if (newProduct == nullptr)
        return false;

    if (newProduct->getPrice() <= 0 ||
        newProduct->getStock() < 0)
        return false;

    int id = newProduct->getProductID();

    if (searchByID(id) != -1)
        return false;

    int position = 0;

    while (position < products.getSize() &&
           products.get(position)->getProductID() < id)
    {
        position++;
    }

    products.add(newProduct);

    for (int i = products.getSize() - 1; i > position; i--)
    {
        products.get(i) = products.get(i - 1);
    }

    products.get(position) = newProduct;

    return true;
}

bool InventoryManager::removeProduct(int id)
{
    int index = searchByID(id);

    if (index == -1)
        return false;

    delete products.get(index);
    products.removeAt(index);

    return true;
}

void InventoryManager::updateProduct(
    int productID,
    int newPrice,
    int newStock)
{
    int index = searchByID(productID);

    if (index == -1)
        return;

    if (newPrice <= 0 || newStock < 0)
        return;

    products.get(index)->setPrice(newPrice);
    products.get(index)->setStock(newStock);
}

void InventoryManager::restockProduct(int productID, int quantity)
{
    int index = searchByID(productID);

    if (index == -1 || quantity <= 0)
        return;

    int newStock = products.get(index)->getStock() + quantity;
    products.get(index)->setStock(newStock);
}

Product* InventoryManager::findProduct(int id)
{
    int index = searchByID(id);

    if (index == -1)
        return nullptr;

    return products.get(index);
}

Product* InventoryManager::findProductByName(string name)
{
    for (int i = 0; i < products.getSize(); i++)
    {
        if (products.get(i)->getName() == name)
            return products.get(i);
    }

    return nullptr;
}

int InventoryManager::getSize()
{
    return products.getSize();
}

Product* InventoryManager::getProduct(int index)
{
    if (index < 0 || index >= products.getSize())
        return nullptr;

    return products.get(index);
}

bool InventoryManager::getSortedProducts(
    DynamicArray<Product*>& sorted,
    char sortKey,
    char sortOrder)
{
    sortKey = static_cast<char>(toupper(sortKey));
    sortOrder = static_cast<char>(toupper(sortOrder));

    if ((sortKey != 'P' && sortKey != 'S') ||
        (sortOrder != 'A' && sortOrder != 'D'))
    {
        return false;
    }

    // Copy product pointers; do not rearrange the original catalogue.
    for (int i = 0; i < products.getSize(); i++)
    {
        sorted.add(products.get(i));
    }

    // Bubble sort the copied pointers.
    for (int i = 0; i < sorted.getSize() - 1; i++)
    {
        for (int j = 0; j < sorted.getSize() - i - 1; j++)
        {
            Product* first = sorted.get(j);
            Product* second = sorted.get(j + 1);

            int firstValue;
            int secondValue;

            if (sortKey == 'P')
            {
                firstValue = first->getPrice();
                secondValue = second->getPrice();
            }
            else
            {
                firstValue = first->getStock();
                secondValue = second->getStock();
            }

            bool shouldSwap = false;

            if (sortOrder == 'A' && firstValue > secondValue)
                shouldSwap = true;

            if (sortOrder == 'D' && firstValue < secondValue)
                shouldSwap = true;

            // Equal prices/stocks are ordered by Product ID ascending.
            if (firstValue == secondValue &&
                first->getProductID() > second->getProductID())
            {
                shouldSwap = true;
            }

            if (shouldSwap)
            {
                sorted.get(j) = second;
                sorted.get(j + 1) = first;
            }
        }
    }

    return true;
}

InventoryManager::~InventoryManager()
{
    for (int i = 0; i < products.getSize(); i++)
    {
        delete products.get(i);
    }
}
