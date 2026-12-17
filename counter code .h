#ifndef COUNTER_H
#define COUNTER_H

#include <iostream>
#include "Customer.h"
#include "CustomerPrint.h"
#include "Queue.h"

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
    Queue<Customer> waitingQueue;

    int openTime;
    int breakAfter;
    int breakDuration;
    int servedSinceBreak;

    int totalCustomersServed;
    int totalBusyTime;
    int totalIdleTime;
    int breakEndTime;

public:
    Counter(int id, CounterType type, int serviceSpeed = 1,
            int openTime = 0, int breakAfter = 0, int breakDuration = 0);
    ~Counter();

    void addCustomerToQueue(Customer* cust);
    Customer* getNextCustomerFromQueue();
    int getQueueSize() const;
    bool hasWaitingCustomers() const;
    Queue<Customer>& getWaitingQueue();

    int getLoad() const;
    void checkOpen(int currentTime);
    void checkBreakEnd(int currentTime);

    void assignCustomer(Customer* cust);
    Customer* releaseCurrentCustomer(int currentTime);
    bool isAvailable() const;
    bool isBusy() const;

    void printStatus();

    int getId() const;
    CounterType getType() const;
    CounterStatus getStatus() const;
    int getServiceSpeed() const;
    int getOpenTime() const;
    int getBreakAfter() const;
    int getBreakDuration() const;
    int getServedSinceBreak() const;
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

#endif
