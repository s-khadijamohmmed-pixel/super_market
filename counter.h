#ifndef COUNTER_H
#define COUNTER_H

#include "Customer.h"
#include "LinkedQueue.h"

enum class CounterType {
    REGULAR,
    EXPRESS
};

enum class CounterStatus {
    AVAILABLE,
    BUSY,
    ON_BREAK,
    CLOSED
};

class Counter {
private:
    int id;
    CounterType type;
    CounterStatus status;
    int serviceSpeed;
    Customer* currentCustomer;
    LinkedQueue<Customer*> waitingQueue;

    int totalCustomersServed;
    int totalBusyTime;
    int totalIdleTime;
    int breakEndTime;

public:
    Counter(int id, CounterType type, int serviceSpeed = 1);
    ~Counter();

    void addCustomerToQueue(Customer* cust);
    Customer* getNextCustomerFromQueue();
    int getQueueSize() const;
    bool hasWaitingCustomers() const;
    LinkedQueue<Customer*>& getWaitingQueue();

    void assignCustomer(Customer* cust);
    Customer* releaseCurrentCustomer();
    bool isAvailable() const;
    bool isBusy() const;

    int getId() const;
    CounterType getType() const;
    CounterStatus getStatus() const;
    int getServiceSpeed() const;
    Customer* getCurrentCustomer() const;
    int getTotalCustomersServed() const;
    int getTotalBusyTime() const;
    int getTotalIdleTime() const;
    int getBreakEndTime() const;

    void setStatus(CounterStatus newStatus);
    void setBreakEndTime(int endTime);
    void incrementBusyTime(int time = 1);
    void incrementIdleTime(int time = 1);
    void incrementCustomersServed();
};

#endif // COUNTER_H
