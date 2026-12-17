#ifndef COUNTER_H
#define COUNTER_H

#include <iostream>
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

    // بيانات إضافية من ملف الـ Input لـ Checkpoint 2
    int openTime;
    int breakAfter;
    int breakDuration;
    int servedSinceBreak;

    int totalCustomersServed;
    int totalBusyTime;
    int totalIdleTime;
    int breakEndTime;

public:
    // ضفنا openTime, breakAfter, breakDuration بقيم افتراضية عشان لو لسه بتنده الكونستركتور القديم
    Counter(int id, CounterType type, int serviceSpeed = 1,
            int openTime = 0, int breakAfter = 0, int breakDuration = 0);
    ~Counter();

    // Queue Management
    void addCustomerToQueue(Customer* cust);
    Customer* getNextCustomerFromQueue();
    int getQueueSize() const;
    bool hasWaitingCustomers() const;
    LinkedQueue<Customer*>& getWaitingQueue();

    // Checkpoint 2 Simulation Logic
    int getLoad() const;
    void checkOpen(int currentTime);
    void checkBreakEnd(int currentTime);

    void assignCustomer(Customer* cust);
    Customer* releaseCurrentCustomer(int currentTime);
    bool isAvailable() const;
    bool isBusy() const;

    // Interactive Console Mode
    void printStatus() const;

    // Getters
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

    // Setters & Increments
    void setStatus(CounterStatus newStatus);
    void setBreakEndTime(int endTime);
    void incrementBusyTime(int time = 1);
    void incrementIdleTime(int time = 1);
    void incrementCustomersServed();
};

#endif // COUNTER_H