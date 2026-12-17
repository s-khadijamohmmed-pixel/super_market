
#include "Simulation.h"
#include <fstream>

using namespace std;

Simulation::Simulation(
    DynamicArray<Counter*>& counters,
    InventoryManager& products,
    EventsList& events,
    SimulationSettings settings)
    : counters(counters), products(products), events(events)
{
    this->settings = settings;
    currentTime = 0;
    nextEvent = 0;
}

Simulation::~Simulation()
{
    for (int i = 0; i < allCustomers.getSize(); i++)
        delete allCustomers.get(i);
}

void Simulation::run()
{
    while (true)
    {
        finishCustomers();

        openCounters();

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
        Counter* counter = counters.get(i);

        if (counter->isBusy())
        {
            Customer* c = counter->getCurrentCustomer();

            if (c->finishTime == currentTime)
            {
                c->finish();
                counter->releaseCurrentCustomer(currentTime);
            }
        }
    }
}

void Simulation::openCounters()
{
    for (int i = 0; i < counters.getSize(); i++)
    {
        counters.get(i)->checkOpen(currentTime);
        counters.get(i)->checkBreakEnd(currentTime);
    }
}

void Simulation::executeEvents()
{
    while (nextEvent < events.getSize())
    {
        Event event = events.getEvent(nextEvent);

        if (event.timestamp != currentTime)
            break;

        switch (event.eventType)
        {
        case 'C':
            checkIn(event);
            break;

        
case 'L':
{
    Customer* c = findCustomer(allCustomers, event.customerID);

    if (c != nullptr && c->Status == WAITING)
    {
        bool removed = false;

        if (c->type == EXPRESS)
        {
            removed = expressQueue.remove(c);
        }
        else if (c->counterid > 0)
        {
            removed = counters.get(c->counterid - 1)
                ->getWaitingQueue().remove(c);
        }

        if (removed)
            c->setLeft();
    }

    break;
}


        case 'U':
        {
            Customer* c = findCustomer(allCustomers, event.customerID);

            if (c != nullptr && c->Status == WAITING)
            {
                for (int i = 0; i < counters.getSize(); i++)
                {
                    if (urgent(c, counters.get(i)->getWaitingQueue(), expressQueue))
                        break;
                }
            }
            break;
        }
        }

        nextEvent++;
    }
}

void Simulation::checkIn(Event event)
{
    Customer* c = new Customer(
        event.customerID,
        charToType(event.customerType),
        event.timestamp
    );

    for (int i = 0; i < event.cartSize; i++)
        c->cart.addLine(event.productIDs[i], event.quantities[i]);

    allCustomers.add(c);

    if (c->type == EXPRESS)
    {
        expressQueue.push(c);
        return;
    }

    Counter* selected = nullptr;

    for (int i = 0; i < counters.getSize(); i++)
    {
        Counter* current = counters.get(i);

        if (current->getStatus() == CounterStatus::CLOSED)
            continue;

        if (selected == nullptr ||
            current->getLoad() < selected->getLoad() ||
            (current->getLoad() == selected->getLoad() &&
             current->getType() == CounterType::REGULAR &&
             selected->getType() == CounterType::EXPRESS))
        {
            selected = current;
        }
    }

    if (selected != nullptr)
        selected->addCustomerToQueue(c);
}

void Simulation::autoEscalateCustomers()
{
    for (int i = 0; i < counters.getSize(); i++)
    {
        autoEscalate(
            counters.get(i)->getWaitingQueue(),
            expressQueue,
            currentTime,
            settings.autoEscalation
        );
    }
}


void Simulation::assignCustomers()
{

    for (int i = 0; i < counters.getSize(); i++)
    {
        Counter* counter = counters.get(i);

        if (!counter->isAvailable())
            continue;

        if (counter->getType() != CounterType::EXPRESS)
            continue;

        while (expressQueue.peek() != nullptr)
        {
            Customer* c = expressQueue.pop();

            startService(counter, c);

            if (c->Status == IN_SERVICE)
                break;
        }
    }


    for (int i = 0; i < counters.getSize(); i++)
    {
        Counter* counter = counters.get(i);

        if (!counter->isAvailable())
            continue;

        if (counter->getType() != CounterType::REGULAR)
            continue;

        while (expressQueue.peek() != nullptr)
        {
            Customer* c = expressQueue.pop();

            startService(counter, c);

            if (c->Status == IN_SERVICE)
                break;
        }
    }


    for (int i = 0; i < counters.getSize(); i++)
    {
        Counter* counter = counters.get(i);

        if (!counter->isAvailable())
            continue;

        while (counter->hasWaitingCustomers())
        {
            Customer* c = counter->getNextCustomerFromQueue();

            startService(counter, c);

            if (c->Status == IN_SERVICE)
                break;
        }
    }
}

void Simulation::startService(Counter* counter, Customer* customer)
{
    for (int i = 0; i < customer->cart.lines.getSize(); i++)
    {
        Cartline& line = customer->cart.lines.get(i);

        Product* p = products.findProduct(line.productID);

        if (p != nullptr)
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
        counter->getId(),
        settings.paymentDuration,
        settings.baggingDuration,
        counter->getServiceSpeed()
    );

    counter->assignCustomer(customer);
}

bool Simulation::hasWaitingCustomers()
{
    if (expressQueue.getSize() > 0)
        return true;

    for (int i = 0; i < counters.getSize(); i++)
    {
        if (counters.get(i)->hasWaitingCustomers())
            return true;
    }

    return false;
}

bool Simulation::hasCustomersInService()
{
    for (int i = 0; i < counters.getSize(); i++)
    {
        if (counters.get(i)->isBusy())
            return true;
    }

    return false;
}

void Simulation::generateOutput(string filename)
{
    ofstream output(filename);

    if (!output.is_open())
        return;

    DynamicArray<Customer*> sorted;

    for (int i = 0; i < allCustomers.getSize(); i++)
    {
        Customer* c = allCustomers.get(i);

        if (c->Status == DONE)
            sorted.add(c);
    }

    for (int i = 1; i < sorted.getSize(); i++)
    {
        Customer* key = sorted.get(i);
        int j = i - 1;

        while (j >= 0 && key->comesBefore(*sorted.get(j)))
        {
            sorted.get(j + 1) = sorted.get(j);
            j--;
        }

        sorted.get(j + 1) = key;
    }

    output << "FT ID CT WT ST ITEMS TOTAL STATUS\n";

    for (int i = 0; i < sorted.getSize(); i++)
    {
        Customer* c = sorted.get(i);

        output << c->finishTime << " "
               << c->id << " "
               << c->checkInTime << " "
               << c->waitingTime << " "
               << c->serviceTime << " "
               << c->accepteditems << " "
               << c->billtotal << " "
               << (c->undone ? "UNDONE" : "OK")
               << "\n";
    }

    output.close();
}
