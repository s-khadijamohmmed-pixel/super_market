#ifndef CUSTOMERSTATS_H
#define CUSTOMERSTATS_H
#include "Customer.h"

// all the numbers the statistics part of the output file needs
struct CustomerStats {
	int total;            // all customers
	int express;          // Express AS CHECKED IN
	int regular;          // Regular AS CHECKED IN
	int served;           // finished service (undone ones still count)
	int unserved;         // everything rejected
	int left;             // left before service
	double avgWait;       // average waiting time of served customers
	double avgService;    // average service time of served customers
	int autoCount;        // automatically escalated customers
	double autoPercent;   // autoCount as % of all Regular customers
	int rejectedUnits;    // total rejected units
};

inline CustomerStats countStats(DynamicArray<Customer*>& all)
{
	CustomerStats s;
	s.total = all.getSize();
	s.express = 0;
	s.regular = 0;
	s.served = 0;
	s.unserved = 0;
	s.left = 0;
	s.autoCount = 0;
	s.rejectedUnits = 0;
	int waitSum = 0;
	int serviceSum = 0;

	for (int i = 0; i < all.getSize(); i++)
	{
		Customer* c = all.get(i);

		// type as checked in
		if (c->originalType == EXPRESS)
			s.express++;
		else
			s.regular++;

		// served / unserved / left
		if (c->Status == DONE)
		{
			s.served++;
			waitSum = waitSum + c->waitingTime;
			serviceSum = serviceSum + c->serviceTime;
		}
		else if (c->Status == UNSERVED)
			s.unserved++;
		else if (c->Status == LEFT)
			s.left++;

		if (c->autoEscalated)
			s.autoCount++;

		s.rejectedUnits = s.rejectedUnits + c->rejectedunits;
	}

	// averages (careful: never divide by 0)
	s.avgWait = 0;
	s.avgService = 0;
	if (s.served > 0)
	{
		s.avgWait = (double)waitSum / s.served;
		s.avgService = (double)serviceSum / s.served;
	}
	s.autoPercent = 0;
	if (s.regular > 0)
		s.autoPercent = 100.0 * s.autoCount / s.regular;

	return s;
}

#endif