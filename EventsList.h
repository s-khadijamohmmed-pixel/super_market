#pragma once

#ifndef EVENTSLIST_H
#define EVENTSLIST_H


#include "Event.h"

template <class T>
class DynamicArray
{
private:

    T* arr;
    int currentSize;
    int capacity;

    void expand();

public:

    // constructor
    DynamicArray();

    // copy constructor
    DynamicArray(const DynamicArray<T>& other);

    // assignment operator
    DynamicArray<T>& operator=(const DynamicArray<T>& other);

    // destructor
    ~DynamicArray();

    // add an element
    void add(const T& item);

    // get an element
    T get(int index) const;

    // get current size
    int getSize() const;
};

class EventsList
{
private:

    DynamicArray<Event> events;

public:

    // add a new event
    void addEvent(const Event& event);

    // get an event by index
    Event getEvent(int index) const;

    // get number of events
    int getSize() const;
};

#endif

