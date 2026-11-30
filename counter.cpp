#include "Counter.h"

Counter::Counter(int id, CounterType type, int serviceSpeed)
    : id(id), type(type), status(CounterStatus::AVAILABLE),
      serviceSpeed(serviceSpeed), currentCustomer(nullptr),
      totalCustomersServed(0), totalBusyTime(0), totalIdleTime(0), breakEndTime(-1) {}

Counter::~Counter() {}

void Counter::addCustomerToQueue(Customer* cust) {
    if (cust == nullptr) return;
    DNode<Customer*>* nodePtr = waitingQueue.enqueue(cust);
    cust->setQueueNodePtr(nodePtr);
    cust->setAssignedCounterId(id);
}

Customer* Counter::getNextCustomerFromQueue() {
    Customer* nextCust = nullptr;
    if (waitingQueue.peek(nextCust)) {
        waitingQueue.dequeue();
        nextCust->setQueueNodePtr(nullptr);
        return nextCust;
    }
    return nullptr;
}

int Counter::getQueueSize() const {
    return waitingQueue.getSize();
}

bool Counter::hasWaitingCustomers() const {
    return !waitingQueue.isEmpty();
}

LinkedQueue<Customer*>& Counter::getWaitingQueue() {
    return waitingQueue;
}

void Counter::assignCustomer(Customer* cust) {
    currentCustomer = cust;
    if (cust != nullptr) {
        status = CounterStatus::BUSY;
        cust->setStatus(CustomerStatus::IN_SERVICE);
        cust->setAssignedCounterId(id);
    }
}

Customer* Counter::releaseCurrentCustomer() {
    Customer* finishedCust = currentCustomer;
    currentCustomer = nullptr;
    if (status == CounterStatus::BUSY) {
        status = CounterStatus::AVAILABLE;
    }
    totalCustomersServed++;
    return finishedCust;
}

bool Counter::isAvailable() const {
    return status == CounterStatus::AVAILABLE && currentCustomer == nullptr;
}

bool Counter::isBusy() const {
    return status == CounterStatus::BUSY && currentCustomer != nullptr;
}

int Counter::getId() const { return id; }
CounterType Counter::getType() const { return type; }
CounterStatus Counter::getStatus() const { return status; }
int Counter::getServiceSpeed() const { return serviceSpeed; }
Customer* Counter::getCurrentCustomer() const { return currentCustomer; }
int Counter::getTotalCustomersServed() const { return totalCustomersServed; }
int Counter::getTotalBusyTime() const { return totalBusyTime; }
int Counter::getTotalIdleTime() const { return totalIdleTime; }
int Counter::getBreakEndTime() const { return breakEndTime; }

void Counter::setStatus(CounterStatus newStatus) { status = newStatus; }
void Counter::setBreakEndTime(int endTime) { breakEndTime = endTime; }
void Counter::incrementBusyTime(int time) { totalBusyTime += time; }
void Counter::incrementIdleTime(int time) { totalIdleTime += time; }
void Counter::incrementCustomersServed() { totalCustomersServed++; }
