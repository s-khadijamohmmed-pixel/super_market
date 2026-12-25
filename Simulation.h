
#ifndef SIMULATION_H
#define SIMULATION_H

#include "FileLoader.h"
#include "CustomerOps.h"
#include "CustomerStats.h"
#include "transaction.cpp"
#include "stack.cpp"
#include <string>

class Simulation
{
private:
    DynamicArray<Counter*>& counters;
    InventoryManager& products;
    EventsList& events;
    SimulationSettings settings;

    DynamicArray<Customer*> allCustomers;
    PriorityQueue<Customer> expressQueue;
    Queue<Customer> pendingRegularQueue;
    Stack<Transaction*> transactionHistory;

    DynamicArray<std::string> operationLogs;
    DynamicArray<std::string> sortReports;

    int currentTime;
    int nextEvent;
    int transactionsCreated;
    int transactionsUndone;
    double totalRevenue;

    void finishCustomers();
