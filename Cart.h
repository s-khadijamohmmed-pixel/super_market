#ifndef CART_H
#define CART_H
#include "DynamicArray.h"

struct Cartline {
	int productID;
	int quantity;
};

class Cart {
public :
	DynamicArray<Cartline> lines;
	int totalItems;

	Cart()
	{
		totalItems = 0;
	}


	void addLine(int productID, int quantity)
	{
		Cartline line;
		line.productID = productID;
		line.quantity = quantity;
		lines.add(line);
		totalItems = totalItems + quantity;
	}
};
#endif