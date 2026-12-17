#ifndef CART_H
#define CART_H
#include "DynamicArray.h"

struct Cartline {
	int productID;
	int quantity;
	int accepted;   
	int price;      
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
		line.accepted = 0;
		line.price = 0;
		lines.add(line);
		totalItems = totalItems + quantity;
	}
};
#endif