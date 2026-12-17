
#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "Cart.h"

enum CustomerType {REGULAR,EXPRESS};
enum CustomerStatus {WAITING,IN_SERVICE,DONE,LEFT,UNSERVED};



inline CustomerType charToType(char c)
{
	if (c == 'E')
		return EXPRESS;
	return REGULAR;
}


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
	CustomerType originalType;   // the type when checking in (for statistics)

	Customer(int id, CustomerType type, int checkInTime)
	{
		this->id = id;
		this->type = type;
		originalType = type;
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


	// did the customer wait more than AutoE? (used for auto escalation)
	bool waitedTooLong(int now, int autoE)
	{
		return now - checkInTime > autoE;
	}

	// call this when a counter takes the customer
	// call it AFTER the stock check, so accepteditems is already set
	void startService(int now, int counter, int pay, int bag, int perItem)
	{
		Status = IN_SERVICE;
		counterid = counter;
		waitingTime = now - checkInTime;                        
		serviceTime = pay + bag + accepteditems * perItem;      
		finishTime = checkInTime + waitingTime + serviceTime;   
	}

	// small functions that only change the status
	void finish() { Status = DONE; }
	void setLeft() { Status = LEFT; }
	void setUnserved() { Status = UNSERVED; }
	void setUndone() { undone = true; }

	

	// used to sort the output: finish time, then items, then ID
	bool comesBefore(Customer& o)
	{
		if (finishTime != o.finishTime) return finishTime < o.finishTime;
		if (accepteditems != o.accepteditems) return accepteditems < o.accepteditems;
		return id < o.id;
	}

};

#endif