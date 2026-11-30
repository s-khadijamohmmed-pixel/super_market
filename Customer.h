
#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "Cart.h"

enum CustomerType {REGULAR,EXPRESS};
enum CustomerStatus {WAITING,IN_SERVICE,DONE,LEFT,UNSERVED};

class Customer {

public:
	int id;
	CustomerType type;
	CustomerStatus Status;
	Cart cart;


	int checkInTime;
	int waitingTime;
	int serviceTime;
	int finishTime;
	int counterid;
	int accepteditems;
	int rejectedunits;
	int billtotal;
	bool autoEscalated;
	bool undone;


	Customer(int id, CustomerType type, int checkInTime)
	{
		this->id = id;
		this->type = type;
		this->checkInTime = checkInTime;
		Status = WAITING;
		waitingTime = 0;
		serviceTime = 0;
		finishTime = 0;
		counterid = -1;
		accepteditems = 0;
		rejectedunits = 0;
		billtotal = 0;
		autoEscalated = false;
		undone = false;

	}

	void escalate(bool automatic)
	{
		type = EXPRESS;
		if (automatic)
			autoEscalated = true;
	}

	int getPriority()
	{
		return checkInTime + 2 * cart.totalItems;
	}

	bool hasHigherPriorityThan(Customer& other)
	{
		if (getPriority() != other.getPriority())
		return getPriority() < other.getPriority();
		return id < other.id;
	}

};

#endif