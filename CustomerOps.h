#ifndef CUSTOMEROPS_H
#define CUSTOMEROPS_H
#include "Customer.h"
#include "Queue.h"
#include "PriorityQueue.h"

// sell one cart line: we sell the smaller of (asked, stock)
// so the stock never goes below 0
// if the product does not exist, do NOT call this (the line stays rejected)
inline void takeLine(Cartline& line, int price, int& stock)
{
	int n = line.quantity;
	if (stock < n)
		n = stock;
	stock = stock - n;
	line.accepted = n;
	line.price = price;
}

// after all lines: count items, rejected units and the bill
// if nothing was sold, the customer is unserved
inline void sumCart(Customer* c)
{
	int items = 0;
	int rejected = 0;
	int total = 0;
	for (int i = 0; i < c->cart.lines.getSize(); i++)
	{
		Cartline& l = c->cart.lines.get(i);
		items = items + l.accepted;
		rejected = rejected + (l.quantity - l.accepted);
		total = total + l.accepted * l.price;
	}
	c->accepteditems = items;
	c->rejectedunits = rejected;
	c->billtotal = total;
	if (items == 0)
		c->setUnserved();
}

// run on each counter queue every time step
// the first customer waited the longest, so stop at the first one who did not wait too long
inline int autoEscalate(Queue<Customer>& q, PriorityQueue<Customer>& pq, int now, int autoE)
{
	int count = 0;
	while (q.peek() != 0 && q.peek()->waitedTooLong(now, autoE))
	{
		Customer* c = q.dequeue();   // take out of the regular queue
		c->escalate(true);           // true = automatic
		pq.push(c);                  // put in the express queue
		count++;
	}
	return count;
}

// U event: move a waiting regular customer to express
inline bool urgent(Customer* c, Queue<Customer>& q, PriorityQueue<Customer>& pq)
{
	// ignore if not found, not waiting, or already express
	if (c == 0 || c->Status != WAITING || c->type != REGULAR)
		return false;
	if (!q.remove(c))
		return false;
	c->escalate(false);              // false = not automatic
	pq.push(c);
	return true;
}

// L event: a waiting customer leaves
inline bool leave(Customer* c, Queue<Customer>& q, PriorityQueue<Customer>& pq)
{
	// ignore if not found or not waiting
	if (c == 0 || c->Status != WAITING)
		return false;
	if (c->type == REGULAR)
		q.remove(c);                 // he is in a counter queue
	else
		pq.remove(c);                // he is in the express queue
	c->setLeft();
	return true;
}

// L and U only give an ID, so we search the list of all customers
inline Customer* findCustomer(DynamicArray<Customer*>& all, int id)
{
	for (int i = 0; i < all.getSize(); i++)
		if (all.get(i)->id == id)
			return all.get(i);
	return 0;   // not found
}

#endif