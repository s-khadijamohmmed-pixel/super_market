
#include "Simulation.h"
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

Simulation::Simulation(
    DynamicArray<Counter*>& c,
    InventoryManager& p,
    EventsList& e,
    SimulationSettings s
) : counters(c), products(p), events(e), settings(s)
{
    transactionsCreated = 0;
    transactionsUndone = 0;
    totalRevenue = 0;
    currentTime = 0;
    nextEvent = 0;
}

Simulation::~Simulation()
{
    for (int i = 0; i < allCustomers.getSize(); i++)
        delete allCustomers.get(i);

    while (!transactionHistory.isEmpty())
        delete transactionHistory.pop();
}

void Simulation::run()
{
    while (true)
    {
        finishCustomers();
        openCounters();
        distributePendingRegularCustomers();
        executeEvents();
        autoEscalateCustomers();
        assignCustomers();

        if (nextEvent >= events.getSize() &&
            !hasWaitingCustomers() &&
            !hasCustomersInService())
            break;

        currentTime++;
    }
}

void Simulation::finishCustomers()
{
    for (int i = 0; i < counters.getSize(); i++)
    {
        Counter* c = counters.get(i);

        if (c->isBusy())
        {
            Customer* customer = c->getCurrentCustomer();

            if (customer && customer->finishTime == currentTime)
            {
                customer->finish();
                createTransaction(customer);
                c->releaseCurrentCustomer(currentTime);
            }
        }
    }
}

void Simulation::openCounters()
{
    for (int i = 0; i < counters.getSize(); i++)
    {
        counters.get(i)->checkBreakEnd(currentTime);
        counters.get(i)->checkOpen(currentTime);
    }
}

Counter* Simulation::chooseRegularCounter()
{
    Counter* best = nullptr;

    for (int i = 0; i < counters.getSize(); i++)
    {
        Counter* c = counters.get(i);

        if (c->getStatus() == CounterStatus::CLOSED)
            continue;

        if (!best ||
            c->getLoad() < best->getLoad() ||
            (c->getLoad() == best->getLoad() &&
             c->getType() == CounterType::REGULAR &&
             best->getType() == CounterType::EXPRESS))
            best = c;
    }

    return best;
}

void Simulation::checkIn(const Event& e)
{
    Customer* customer = new Customer(
        e.customerID,
        charToType(e.customerType),
        e.timestamp
    );

    for (int i = 0; i < e.cartSize; i++)
        customer->cart.addLine(e.productIDs[i], e.quantities[i]);

    allCustomers.add(customer);

    if (customer->type == EXPRESS)
        expressQueue.push(customer);
    else
    {
        Counter* c = chooseRegularCounter();

        if (c)
            c->addCustomerToQueue(customer);
        else
            pendingRegularQueue.enqueue(customer);
    }
}

void Simulation::distributePendingRegularCustomers()
{
    while (pendingRegularQueue.peek() != nullptr)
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
            Customer* customer = findCustomer(allCustomers, e.customerID);

            if (customer && customer->Status == WAITING)
            {
                bool removed = false;

                if (customer->type == EXPRESS)
                    removed = expressQueue.remove(customer);
                else
                {
                    removed = pendingRegularQueue.remove(customer);

                    for (int i = 0; !removed && i < counters.getSize(); i++)
                        removed = counters.get(i)->getWaitingQueue().remove(customer);
                }

                if (removed)
                    customer->setLeft();
            }
            break;
        }

        case 'U':
        {
            Customer* customer = findCustomer(allCustomers, e.customerID);

            if (customer && customer->Status == WAITING &&
                customer->type == REGULAR)
            {
                bool moved = urgent(customer, pendingRegularQueue, expressQueue);

                for (int i = 0; !moved && i < counters.getSize(); i++)
                    moved = urgent(
                        customer,
                        counters.get(i)->getWaitingQueue(),
                        expressQueue
                    );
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

        nextEvent++;
    }
}

void Simulation::processProductEvent(const Event& e)
{
    Product* p = nullptr;
    ostringstream msg;

    switch (e.eventType)
    {
    case 'A':
    {
        Product* added = new Product(
            e.productID, e.productName, e.category, e.price, e.stock
        );

        if (!products.addProduct(added))
        {
            delete added;
            msg << "ADD " << e.productID << " -> REJECTED";
        }
        else
            msg << "ADD " << e.productID << " -> OK";

        break;
    }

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

    report << "--- Sort Report ---\n";

    for (int i = 0; i < sorted.getSize(); i++)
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

    for (int i = 0; i < customer->cart.lines.getSize(); i++)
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
    for (int i = 0; i < counters.getSize(); i++)
    {
        Counter* c = counters.get(i);

        if (c->getType() == CounterType::EXPRESS && c->isAvailable())
        {
            while (expressQueue.peek() && c->isAvailable())
                startService(c, expressQueue.pop());
        }
    }

    for (int i = 0; i < counters.getSize(); i++)
    {
        Counter* c = counters.get(i);

        if (c->getType() == CounterType::REGULAR && c->isAvailable())
        {
            while (expressQueue.peek() && c->isAvailable())
                startService(c, expressQueue.pop());
        }
    }

    for (int i = 0; i < counters.getSize(); i++)
    {
        Counter* c = counters.get(i);

        while (c->isAvailable() && c->hasWaitingCustomers())
            startService(c, c->getNextCustomerFromQueue());
    }
}

void Simulation::autoEscalateCustomers()
{
    int i = 0;

    while (i < pendingRegularQueue.getSize())
    {
        Customer* customer = pendingRegularQueue.getAt(i);

        if (customer->waitedTooLong(currentTime, settings.autoEscalation))
        {
            pendingRegularQueue.remove(customer);
            customer->escalate(true);
            expressQueue.push(customer);
        }
        else
            i++;
    }

    for (int c = 0; c < counters.getSize(); c++)
    {
        Queue<Customer>& q = counters.get(c)->getWaitingQueue();
        int j = 0;

        while (j < q.getSize())
        {
            Customer* customer = q.getAt(j);

            if (customer->waitedTooLong(currentTime, settings.autoEscalation))
            {
                q.remove(customer);
                customer->escalate(true);
                expressQueue.push(customer);
            }
            else
                j++;
        }
    }
}

void Simulation::createTransaction(Customer* customer)
{
    if (!customer || customer->accepteditems <= 0)
        return;

    Transaction* t = new Transaction(
        ++transactionsCreated,
        customer->id,
        customer->counterid,
        customer->finishTime
    );

    for (int i = 0; i < customer->cart.lines.getSize(); i++)
    {
        Cartline& line = customer->cart.lines.get(i);

        if (line.accepted > 0)
            t->addLine(TransactionLine(
                line.productID, line.accepted, line.price
            ));
    }

    transactionHistory.push(t);
    totalRevenue += t->getBillTotal();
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

    for (int i = 0; i < lines.getSize(); i++)
    {
        TransactionLine& line = lines.getAt(i);
        Product* p = products.findProduct(line.getProductID());

        if (p)
            p->setStock(p->getStock() + line.getAcceptedQuantity());
    }

    totalRevenue -= t->getBillTotal();
    transactionsUndone++;

    Customer* customer = findCustomer(allCustomers, t->getCustomerID());

    if (customer)
        customer->setUndone();

    logOperation("[t=" + to_string(currentTime) + "] UNDO T" +
                 to_string(t->getTransactionNumber()));

    delete t;
}

void Simulation::logOperation(const string& message)
{
    operationLogs.add(message);
}

bool Simulation::hasWaitingCustomers()
{
    if (expressQueue.getSize() || pendingRegularQueue.getSize())
        return true;

    for (int i = 0; i < counters.getSize(); i++)
        if (counters.get(i)->hasWaitingCustomers())
            return true;

    return false;
}

bool Simulation::hasCustomersInService()
{
    for (int i = 0; i < counters.getSize(); i++)
        if (counters.get(i)->isBusy())
            return true;

    return false;
}

void Simulation::generateOutput(string filename)
{
    ofstream out(filename);

    if (!out.is_open())
        return;

    out << "FT ID CT WT ST ITEMS TOTAL STATUS\n";

    for (int i = 0; i < allCustomers.getSize(); i++)
    {
        Customer* c = allCustomers.get(i);

        out << c->finishTime << " "
            << c->id << " "
            << c->checkInTime << " "
            << c->waitingTime << " "
            << c->serviceTime << " "
            << c->accepteditems << " "
            << c->billtotal << " "
            << (c->undone ? "UNDONE" : "OK") << "\n";
    }

    out << "\n--- Operations ---\n";

    for (int i = 0; i < operationLogs.getSize(); i++)
        out << operationLogs.get(i) << "\n";

    for (int i = 0; i < sortReports.getSize(); i++)
        out << sortReports.get(i) << "\n";

    CustomerStats stats = countStats(allCustomers);

    out << "\n--- Statistics ---\n";
    out << "Customers: " << stats.total << "\n";
    out << "Served: " << stats.served << "\n";
    out << "Unserved: " << stats.unserved << "\n";
    out << "Left: " << stats.left << "\n";
    out << fixed << setprecision(2);
    out << "Average wait: " << stats.avgWait << "\n";
    out << "Average service: " << stats.avgService << "\n";
    out << "Transactions: " << transactionsCreated << "\n";
    out << "Undone: " << transactionsUndone << "\n";
    out << "Revenue: " << totalRevenue << "\n";
    out << "Rejected units: " << stats.rejectedUnits << "\n";

    out << "\nZero-stock products:\n";

    for (int i = 0; i < products.getSize(); i++)
    {
        Product* p = products.getProduct(i);

        if (p && p->getStock() == 0)
            out << p->getProductID() << " " << p->getName() << "\n";
    }

    out.close();
}
