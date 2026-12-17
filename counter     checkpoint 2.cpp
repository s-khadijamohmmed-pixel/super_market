#include "Counter.h"

Counter::Counter(int id, CounterType type, int serviceSpeed,
                 int openTime, int breakAfter, int breakDuration)
    : id(id), type(type),
      status(openTime > 0 ? CounterStatus::CLOSED : CounterStatus::AVAILABLE),
      serviceSpeed(serviceSpeed), currentCustomer(nullptr),
      openTime(openTime), breakAfter(breakAfter), breakDuration(breakDuration),
      servedSinceBreak(0), totalCustomersServed(0), totalBusyTime(0),
      totalIdleTime(0), breakEndTime(-1) {}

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

// --- Checkpoint 2 Methods ---

int Counter::getLoad() const {
    int extra = (status == CounterStatus::BUSY || status == CounterStatus::ON_BREAK) ? 1 : 0;
    return waitingQueue.getSize() + extra;
}

void Counter::checkOpen(int currentTime) {
    if (status == CounterStatus::CLOSED && currentTime == openTime) {
        status = CounterStatus::AVAILABLE;
    }
}

void Counter::checkBreakEnd(int currentTime) {
    if (status == CounterStatus::ON_BREAK && currentTime == breakEndTime) {
        status = CounterStatus::AVAILABLE;
        breakEndTime = -1;
    }
}

void Counter::assignCustomer(Customer* cust) {
    currentCustomer = cust;
    if (cust != nullptr) {
        status = CounterStatus::BUSY;
        cust->setStatus(CustomerStatus::IN_SERVICE);
        cust->setAssignedCounterId(id);
    }
}

Customer* Counter::releaseCurrentCustomer(int currentTime) {
    Customer* finishedCust = currentCustomer;
    currentCustomer = nullptr;

    if (finishedCust != nullptr) {
        totalCustomersServed++;
        servedSinceBreak++;
    }

    if (breakAfter > 0 && servedSinceBreak >= breakAfter) {
        status = CounterStatus::ON_BREAK;
        breakEndTime = currentTime + breakDuration;
        servedSinceBreak = 0;
    } else if (status == CounterStatus::BUSY) {
        status = CounterStatus::AVAILABLE;
    }

    return finishedCust;
}

bool Counter::isAvailable() const {
    return status == CounterStatus::AVAILABLE && currentCustomer == nullptr;
}

bool Counter::isBusy() const {
    return status == CounterStatus::BUSY && currentCustomer != nullptr;
}

void Counter::printStatus() const {
    std::cout << "Counter " << id
              << (type == CounterType::EXPRESS ? " (Express): " : " (Standard): ");

    if (status == CounterStatus::CLOSED) {
        std::cout << "not open yet";
    } else if (status == CounterStatus::AVAILABLE) {
        std::cout << "free";
    } else if (status == CounterStatus::ON_BREAK) {
        std::cout << "on break until t=" << breakEndTime;
    } else if (status == CounterStatus::BUSY && currentCustomer != nullptr) {
        std::cout << "busy with customer " << currentCustomer->getId()
                  << " until t=" << currentCustomer->getFinishTime();
    }

    std::cout << "\n  Queue: ";
    if (waitingQueue.isEmpty()) {
        std::cout << "(empty)";
    } else {
        // لو عامل دالة print() في LinkedQueue ناديها هنا
        waitingQueue.print();
    }
    std::cout << "\n";
}

// --- Getters ---

int Counter::getId() const { return id; }
CounterType Counter::getType() const { return type; }
CounterStatus Counter::getStatus() const { return status; }
int Counter::getServiceSpeed() const { return serviceSpeed; }
int Counter::getOpenTime() const { return openTime; }
int Counter::getBreakAfter() const { return breakAfter; }
int Counter::getBreakDuration() const { return breakDuration; }
int Counter::getServedSinceBreak() const { return servedSinceBreak; }
Customer* Counter::getCurrentCustomer() const { return currentCustomer; }
int Counter::getTotalCustomersServed() const { return totalCustomersServed; }
int Counter::getTotalBusyTime() const { return totalBusyTime; }
int Counter::getTotalIdleTime() const { return totalIdleTime; }
int Counter::getBreakEndTime() const { return breakEndTime; }

// --- Setters & Increments ---

void Counter::setStatus(CounterStatus newStatus) { status = newStatus; }
void Counter::setBreakEndTime(int endTime) { breakEndTime = endTime; }
void Counter::incrementBusyTime(int time) { totalBusyTime += time; }
void Counter::incrementIdleTime(int time) { totalIdleTime += time; }
void Counter::incrementCustomersServed() { totalCustomersServed++; }