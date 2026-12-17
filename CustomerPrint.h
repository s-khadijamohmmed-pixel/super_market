#ifndef CUSTOMERPRINT_H
#define CUSTOMERPRINT_H
#include <iostream>
#include "Customer.h"
#include "Queue.h"
#include "PriorityQueue.h"

// the heap array is not sorted, so copy the pointers and sort the copy
// (insertion sort: simple, and fine for printing)
// "out" must be an empty DynamicArray
inline void expressInOrder(PriorityQueue<Customer>& pq, DynamicArray<Customer*>& out)
{
	for (int i = 0; i < pq.getSize(); i++)
		out.add(pq.getAt(i));                  // copies only POINTERS

	for (int i = 1; i < out.getSize(); i++)
	{
		Customer* key = out.get(i);
		int j = i - 1;
		while (j >= 0 && key->hasHigherPriorityThan(*out.get(j)))
		{
			out.get(j + 1) = out.get(j);       // move the worse one right
			j--;
		}
		out.get(j + 1) = key;
	}
}

// prints a counter queue like:  [4 5]
inline void printRegular(Queue<Customer>& q)
{
	if (q.getSize() == 0)
	{
		std::cout << "(empty)";
		return;
	}
	std::cout << "[";
	for (int i = 0; i < q.getSize(); i++)
	{
		if (i > 0) std::cout << " ";
		std::cout << q.getAt(i)->id;
	}
	std::cout << "]";
}

// prints the waiting Express customers in priority order
inline void printExpress(PriorityQueue<Customer>& pq)
{
	if (pq.getSize() == 0)
	{
		std::cout << "(none)";
		return;
	}
	DynamicArray<Customer*> sorted;
	expressInOrder(pq, sorted);
	std::cout << "[";
	for (int i = 0; i < sorted.getSize(); i++)
	{
		if (i > 0) std::cout << " ";
		std::cout << sorted.get(i)->id;
	}
	std::cout << "]";
}

#endif