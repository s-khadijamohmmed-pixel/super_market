#include <iostream>
#include "CustomerOps.h"
using namespace std;

int main()
{
	Customer* a = new Customer(1, charToType('R'), 3);

	a->cart.addLine(101, 2);
	a->cart.addLine(102, 1);

	int stock101 = 40, stock102 = 0;

	takeLine(a->cart.lines.get(0), 25, stock101);
	takeLine(a->cart.lines.get(1), 10, stock102);

	sumCart(a);
	cout << "Accepted: " << a->accepteditems << endl;
	cout << "Rejected: " << a->rejectedunits << endl;
	cout << "Total: " << a->billtotal << endl;

	a->startService(10, 1, 2, 4, 2);

	cout << "WT: " << a->waitingTime << endl;
	cout << "ST: " << a->serviceTime << endl;
	cout << "FT: " << a->finishTime << endl;
	cout << a->undone << endl;    // 0 = OK, 1 = UNDONE

	Queue<Customer> q;
	PriorityQueue<Customer> pq;
	DynamicArray<Customer*> all;
	Customer* b = new Customer(2, REGULAR, 0);
	b->cart.addLine(101, 1);
	Customer* c = new Customer(3, REGULAR, 10);
	c->cart.addLine(101, 1);
	all.add(b);
	all.add(c);
	q.enqueue(b);
	q.enqueue(c);

	cout << "Auto: " << autoEscalate(q, pq, 20, 15) << endl;
	cout << "Urgent 3: " << urgent(findCustomer(all, 3), q, pq) << endl;
	cout << "Leave 3: " << leave(c, q, pq) << endl;
	cout << "Express size: " << pq.getSize() << endl;

	delete a;
	delete b;
	delete c;
	return 0;
}