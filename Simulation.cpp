
#include "Simulation.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>

using namespace std;

Simulation::Simulation(DynamicArray<Counter*>& c, InventoryManager& p,
    EventsList& e, SimulationSettings s)
    : counters(c), products(p), events(e), settings(s),
    currentTime(0), nextEvent(0), transactionsCreated(0),
    transactionsUndone(0), totalRevenue(0.0),
    finished(false), hasStepped(false),
    done(false), shownTime(0)
{
}

Simulation::~Simulation()
{
    for (int i = 0; i < allCustomers.getSize(); ++i)
        delete allCustomers.get(i);

    for (int i = 0; i < allTransactions.getSize(); ++i)
        delete allTransactions.get(i);
}

void Simulation::run(bool interactive)
{
    while (step())
    {
        if (interactive)
        {
            printSnapshot();

            if (!done)
            {
                cout << "-- press Enter to continue --";
                cout.flush();
                cin.get();
            }
        }
    }
}

bool Simulation::step()
{
    if (done)
        return false;

    shownTime = currentTime;

    finishCustomers();
    openCounters();
    distributePendingRegularCustomers();
    executeEvents();
    autoEscalateCustomers();
    assignCustomers();

    done = nextEvent == events.getSize() &&
        !hasWaitingCustomers() &&
        !hasCustomersInService();

    finished = done;
    hasStepped = true;

    if (!done)
        ++currentTime;

    return true;
}

bool Simulation::isDone() const
{
    return done;
}

bool Simulation::isFinished() const
{
    return done;
}

int Simulation::getCurrentTime() const
{
    return shownTime;
}

void Simulation::printSnapshot()
{
    cout << "\n======== Timestep " << shownTime
        << " ========\n";

    for (int i = 0; i < counters.getSize(); ++i)
        counters.get(i)->printStatus();

    cout << "Waiting Express: ";
    printExpress(expressQueue);
    cout << "\n";

    cout << "In-Service: ";
    bool anyInService = false;

    for (int i = 0; i < counters.getSize(); ++i)
    {
        Counter* counter = counters.get(i);
        Customer* customer = counter->getCurrentCustomer();

        if (counter->isBusy() && customer != nullptr)
        {
            if (anyInService)
                cout << " ";

            cout << "[" << customer->id << " -> C"
                << counter->getId() << "]";

            anyInService = true;
        }
    }

    if (!anyInService)
        cout << "(none)";

    CustomerStats stats = countStats(allCustomers);

    cout << "\nDone so far: " << stats.served
        << "   Transactions: " << transactionHistory.getSize()
        << "\n";

    const int lowStockThreshold = 15;

    cout << "Low/zero stock (" << lowStockThreshold
        << " or less): ";

    bool foundLowStock = false;

    for (int i = 0; i < products.getSize(); ++i)
    {
        Product* product = products.getProduct(i);

        if (product != nullptr && product->getStock() <= lowStockThreshold)
        {
            if (foundLowStock)
                cout << ", ";

            cout << product->getProductID() << " "
                << product->getName() << " ("
                << product->getStock() << ")";

            foundLowStock = true;
        }
    }

    if (!foundLowStock)
        cout << "(none)";

    cout << "\n";
}

void Simulation::finishCustomers()
{
    for (int i = 0; i < counters.getSize(); ++i)
    {
        Counter* c = counters.get(i);
        Customer* customer = c->getCurrentCustomer();

        if (c->isBusy() && customer &&
            customer->finishTime == currentTime)
        {
            customer->finish();
            createTransaction(customer);
            c->releaseCurrentCustomer(currentTime);
        }
    }
}

void Simulation::openCounters()
{
    for (int i = 0; i < counters.getSize(); ++i)
    {
        counters.get(i)->checkBreakEnd(currentTime);
        counters.get(i)->checkOpen(currentTime);
    }
}

Counter* Simulation::chooseRegularCounter()
{
    Counter* best = nullptr;

    for (int i = 0; i < counters.getSize(); ++i)
    {
        Counter* c = counters.get(i);

        if (c->getStatus() == CounterStatus::CLOSED)
            continue;

        if (!best || c->getLoad() < best->getLoad() ||
            (c->getLoad() == best->getLoad() &&
                ((c->getType() == CounterType::REGULAR &&
                    best->getType() == CounterType::EXPRESS) ||
                    (c->getType() == best->getType() &&
                        c->getId() < best->getId()))))
        {
            best = c;
        }
    }

    return best;
}

void Simulation::checkIn(const Event& e)
{
    Customer* c = new Customer(
        e.customerID,
        charToType(e.customerType),
        e.timestamp
    );

    for (int i = 0; i < e.cartSize; ++i)
        c->cart.addLine(e.productIDs[i], e.quantities[i]);

    allCustomers.add(c);

    if (c->type == EXPRESS)
        expressQueue.push(c);
    else
    {
        Counter* counter = chooseRegularCounter();

        if (counter)
            counter->addCustomerToQueue(c);
        else
            pendingRegularQueue.enqueue(c);
    }
}

void Simulation::distributePendingRegularCustomers()
{
    while (pendingRegularQueue.peek())
    {
        Counter* c = chooseRegularCounter();

        if (!c)
            break;

        c->addCustomerToQueue(pendingRegularQueue.dequeue());
    }
}

void Simulation::executeEvents()
{
    while (nextEvent < events.getSize())
    {
        Event e = events.getEvent(nextEvent);

        if (e.timestamp != currentTime)
            break;

        switch (e.eventType)
        {
        case 'C':
            checkIn(e);
            break;

        case 'L':
        {
            Customer* c = findCustomer(allCustomers, e.customerID);

            if (c && c->Status == WAITING)
            {
                bool removed = c->type == EXPRESS
                    ? expressQueue.remove(c)
                    : pendingRegularQueue.remove(c);

                for (int i = 0; !removed &&
                    c->type == REGULAR &&
                    i < counters.getSize(); ++i)
                {
                    removed = counters.get(i)->getWaitingQueue().remove(c);
                }

                if (removed)
                    c->setLeft();
            }
            break;
        }

        case 'U':
        {
            Customer* c = findCustomer(allCustomers, e.customerID);

            if (c && c->Status == WAITING && c->type == REGULAR)
            {
                bool moved = urgent(
                    c,
                    pendingRegularQueue,
                    expressQueue
                );

                for (int i = 0; !moved && i < counters.getSize(); ++i)
                {
                    moved = urgent(
                        c,
                        counters.get(i)->getWaitingQueue(),
                        expressQueue
                    );
                }
            }
            break;
        }

        case 'A':
        case 'D':
        case 'M':
        case 'R':
        case 'F':
        case 'G':
            processProductEvent(e);
            break;

        case 'O':
            processSortEvent(e);
            break;

        case 'Z':
            undoTransaction();
            break;
        }

        ++nextEvent;
    }
}

void Simulation::processProductEvent(const Event& e)
{
    Product* p = nullptr;
    ostringstream msg;

    switch (e.eventType)
    {
    case 'A':
        p = new Product(
            e.productID,
            e.productName,
            e.category,
            e.price,
            e.stock
        );

        if (products.addProduct(p))
            msg << "ADD " << e.productID << " -> OK";
        else
        {
            delete p;
            msg << "ADD " << e.productID << " -> REJECTED";
        }
        break;

    case 'D':
        msg << "DELETE " << e.productID << " -> "
            << (products.removeProduct(e.productID) ? "OK" : "NOT FOUND");
        break;

    case 'M':
        p = products.findProduct(e.productID);

        if (p && e.price > 0 && e.stock >= 0)
        {
            products.updateProduct(e.productID, e.price, e.stock);
            msg << "UPDATE " << e.productID << " -> OK";
        }
        else
            msg << "UPDATE " << e.productID << " -> REJECTED";
        break;

    case 'R':
        p = products.findProduct(e.productID);

        if (p && e.quantity > 0)
        {
            products.restockProduct(e.productID, e.quantity);
            msg << "RESTOCK " << e.productID << " -> OK";
        }
        else
            msg << "RESTOCK " << e.productID << " -> REJECTED";
        break;

    case 'F':
        p = products.findProduct(e.productID);
        break;

    case 'G':
        p = products.findProductByName(e.searchName);
        break;
    }

    if (e.eventType == 'F' || e.eventType == 'G')
    {
        if (p)
            msg << "FIND " << p->getProductID() << " "
                << p->getName() << " price=" << p->getPrice()
                << " stock=" << p->getStock();
        else
            msg << "PRODUCT NOT FOUND";
    }

    logOperation("[t=" + to_string(currentTime) + "] " + msg.str());
}

void Simulation::processSortEvent(const Event& e)
{
    DynamicArray<Product*> sorted;

    if (!products.getSortedProducts(sorted, e.sortKey, e.sortOrder))
    {
        logOperation("[t=" + to_string(currentTime) + "] SORT REJECTED");
        return;
    }

    ostringstream report;
    report << "--- Sort Report (t=" << currentTime << ") ---\n";

    for (int i = 0; i < sorted.getSize(); ++i)
    {
        Product* p = sorted.get(i);

        report << p->getProductID() << " "
            << p->getName() << " "
            << p->getPrice() << " "
            << p->getStock() << "\n";
    }

    sortReports.add(report.str());
}

void Simulation::startService(Counter* c, Customer* customer)
{
    if (!c || !customer)
        return;

    for (int i = 0; i < customer->cart.lines.getSize(); ++i)
    {
        Cartline& line = customer->cart.lines.get(i);
        Product* p = products.findProduct(line.productID);

        if (p)
        {
            int stock = p->getStock();
            takeLine(line, p->getPrice(), stock);
            p->setStock(stock);
        }
    }

    sumCart(customer);

    if (customer->Status == UNSERVED)
        return;

    customer->startService(
        currentTime,
        c->getId(),
        settings.paymentDuration,
        settings.baggingDuration,
        c->getServiceSpeed()
    );

    c->assignCustomer(customer);
}

void Simulation::assignCustomers()
{
    for (int pass = 0; pass < 2; ++pass)
    {
        for (int i = 0; i < counters.getSize(); ++i)
        {
            Counter* c = counters.get(i);

            bool preferred = pass == 0
                ? c->getType() == CounterType::EXPRESS
                : c->getType() == CounterType::REGULAR;

            while (preferred && c->isAvailable() && expressQueue.peek())
                startService(c, expressQueue.pop());
        }
    }

    if (expressQueue.getSize())
        return;

    for (int i = 0; i < counters.getSize(); ++i)
    {
        Counter* c = counters.get(i);

        while (c->isAvailable() && c->hasWaitingCustomers())
            startService(c, c->getNextCustomerFromQueue());
    }
}

void Simulation::autoEscalateCustomers()
{
    autoEscalate(
        pendingRegularQueue,
        expressQueue,
        currentTime,
        settings.autoEscalation
    );

    for (int i = 0; i < counters.getSize(); ++i)
    {
        autoEscalate(
            counters.get(i)->getWaitingQueue(),
            expressQueue,
            currentTime,
            settings.autoEscalation
        );
    }
}

void Simulation::createTransaction(Customer* c)
{
    if (!c || c->accepteditems == 0)
        return;

    Transaction* t = new Transaction(
        ++transactionsCreated,
        c->id,
        c->counterid,
        c->finishTime
    );

    for (int i = 0; i < c->cart.lines.getSize(); ++i)
    {
        Cartline& line = c->cart.lines.get(i);

        if (line.accepted > 0)
        {
            t->addLine(
                TransactionLine(
                    line.productID,
                    line.accepted,
                    line.price
                )
            );
        }
    }

    totalRevenue += t->getBillTotal();

    allTransactions.add(t);
    transactionHistory.push(t);
}

void Simulation::undoTransaction()
{
    if (transactionHistory.isEmpty())
    {
        logOperation("[t=" + to_string(currentTime) + "] UNDO EMPTY");
        return;
    }

    Transaction* t = transactionHistory.pop();

    LinkedList<TransactionLine>& lines = t->getAcceptedLines();
    ostringstream msg;

    msg << "[t=" << currentTime << "] UNDO T"
        << t->getTransactionNumber();

    for (int i = 0; i < lines.getSize(); ++i)
    {
        TransactionLine& line = lines.getAt(i);
        Product* p = products.findProduct(line.getProductID());

        if (p)
            p->setStock(p->getStock() + line.getAcceptedQuantity());
        else
            msg << "; returned product "
                << line.getProductID() << " discarded";
    }

    totalRevenue -= t->getBillTotal();
    ++transactionsUndone;

    t->setUndone();

    Customer* c = findCustomer(allCustomers, t->getCustomerID());

    if (c)
        c->setUndone();

    logOperation(msg.str());
}

bool Simulation::hasWaitingCustomers()
{
    if (expressQueue.getSize() || pendingRegularQueue.getSize())
        return true;

    for (int i = 0; i < counters.getSize(); ++i)
    {
        if (counters.get(i)->hasWaitingCustomers())
            return true;
    }

    return false;
}

bool Simulation::hasCustomersInService()
{
    for (int i = 0; i < counters.getSize(); ++i)
    {
        if (counters.get(i)->isBusy())
            return true;
    }

    return false;
}

void Simulation::logOperation(const string& message)
{
    operationLogs.add(message);
}

string Simulation::statusText()
{
    CustomerStats s = countStats(allCustomers);

    ostringstream out;

    out << "Time step: " << shownTime
        << (done ? " (finished)" : "")
        << "\nServed: " << s.served
        << "\nUnserved: " << s.unserved
        << "\nLeft: " << s.left
        << "\nExpress waiting: " << expressQueue.getSize()
        << "\nTransactions: " << transactionHistory.getSize()
        << "\nRevenue: " << fixed << setprecision(2) << totalRevenue
        << "\n\nCounters:";

    for (int i = 0; i < counters.getSize(); ++i)
    {
        Counter* c = counters.get(i);

        out << "\nC" << c->getId() << ": ";

        if (c->getStatus() == CounterStatus::CLOSED)
            out << "closed";
        else if (c->isBusy() && c->getCurrentCustomer())
            out << "serving " << c->getCurrentCustomer()->id;
        else
            out << "not serving";
    }

    return out.str();
}

void Simulation::generateOutput(string filename)
{
    ofstream out(filename);

    if (!out)
        return;

    DynamicArray<Customer*> doneCustomers;

    for (int i = 0; i < allCustomers.getSize(); ++i)
    {
        if (allCustomers.get(i)->Status == DONE)
            doneCustomers.add(allCustomers.get(i));
    }

    for (int i = 1; i < doneCustomers.getSize(); ++i)
    {
        Customer* key = doneCustomers.get(i);
        int j = i - 1;

        while (j >= 0 && key->comesBefore(*doneCustomers.get(j)))
        {
            doneCustomers.get(j + 1) = doneCustomers.get(j);
            --j;
        }

        doneCustomers.get(j + 1) = key;
    }

    out << "FT ID CT WT ST ITEMS TOTAL STATUS\n";

    for (int i = 0; i < doneCustomers.getSize(); ++i)
    {
        Customer* c = doneCustomers.get(i);

        out << c->finishTime << ' ' << c->id << ' '
            << c->checkInTime << ' ' << c->waitingTime << ' '
            << c->serviceTime << ' ' << c->accepteditems << ' '
            << c->billtotal << ' '
            << (c->undone ? "UNDONE" : "OK") << '\n';
    }

    out << "\n--- Operations ---\n";

    for (int i = 0; i < operationLogs.getSize(); ++i)
        out << operationLogs.get(i) << '\n';

    for (int i = 0; i < sortReports.getSize(); ++i)
        out << sortReports.get(i) << '\n';

    CustomerStats s = countStats(allCustomers);

    int totalCounters = counters.getSize();
    int expressCounters = 0;
    int regularCounters = 0;

    for (int i = 0; i < counters.getSize(); ++i)
    {
        if (counters.get(i)->getType() == CounterType::EXPRESS)
            expressCounters++;
        else
            regularCounters++;
    }

    out << "\n--- Statistics ---\n"
        << "Customers: " << s.total
        << " [Express: " << s.express
        << ", Regular: " << s.regular << "]\n"

        << "Served: " << s.served
        << ", Unserved: " << s.unserved
        << ", Left: " << s.left << '\n'

        << "Counters: " << totalCounters
        << " [Express: " << expressCounters
        << ", Standard: " << regularCounters << "]\n"

        << fixed << setprecision(2)

        << "Average wait: " << s.avgWait << '\n'
        << "Average service: " << s.avgService << '\n'

        << "Auto-escalated: " << s.autoCount
        << " (" << s.autoPercent << "%)\n"

        << "Transactions: " << transactionsCreated
        << ", Undone: " << transactionsUndone
        << ", Revenue: " << totalRevenue << '\n'

        << "Rejected units: " << s.rejectedUnits << '\n';

    out << "\nZero-stock products:\n";

    for (int i = 0; i < products.getSize(); ++i)
    {
        Product* p = products.getProduct(i);

        if (p && p->getStock() == 0)
        {
            out << p->getProductID() << ' '
                << p->getName() << '\n';
        }
    }
}

DynamicArray<Transaction*>& Simulation::getAllTransactions()
{
    return allTransactions;
}

CustomerStats Simulation::getCustomerStatistics()
{
    return countStats(allCustomers);
}

int Simulation::getWaitingCustomers()
{
    int waiting = 0;

    waiting += expressQueue.getSize();
    waiting += pendingRegularQueue.getSize();

    for (int i = 0; i < counters.getSize(); ++i)
        waiting += counters.get(i)->getQueueSize();

    return waiting;
}

int Simulation::getInServiceCustomers()
{
    int inService = 0;

    for (int i = 0; i < counters.getSize(); ++i)
    {
        if (counters.get(i)->isBusy())
            inService++;
    }

    return inService;
}

double Simulation::getTotalRevenue()
{
    return totalRevenue;
}

const DynamicArray<Customer*>& Simulation::getCustomers() const
{
    return allCustomers;
}

const DynamicArray<Counter*>& Simulation::getCounters() const
{
    return counters;
}

const InventoryManager& Simulation::getProducts() const
{
    return products;
}


DynamicArray<Counter*>& Simulation::getCounters()
{
    return counters;
}

InventoryManager& Simulation::getInventory()
{
    return products;
}

PriorityQueue<Customer>& Simulation::getExpressQueue()
{
    return expressQueue;
}

