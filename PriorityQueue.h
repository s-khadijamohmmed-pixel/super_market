#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H
#include "DynamicArray.h"

template <typename T>
class PriorityQueue {
private:
    DynamicArray<T*> heap;

    bool better(int i, int j) {
        return heap.get(i)->hasHigherPriorityThan(*heap.get(j));
    }

    void swapItems(int i, int j) {
        T* temp = heap.get(i);
        heap.get(i) = heap.get(j);
        heap.get(j) = temp;
    }

    void siftUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (!better(i, parent)) break;
            swapItems(i, parent);
            i = parent;
        }
    }

    void siftDown(int i) {
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;
            if (left < heap.getSize() && better(left, best)) best = left;
            if (right < heap.getSize() && better(right, best)) best = right;
            if (best == i) break;
            swapItems(i, best);
            i = best;
        }
    }

public:
    void push(T* item) {
        heap.add(item);
        siftUp(heap.getSize() - 1);
    }

    T* peek() {
        if (heap.getSize() == 0) return 0;
        return heap.get(0);
    }

    T* pop() {
        if (heap.getSize() == 0) return 0;
        T* top = heap.get(0);
        int last = heap.getSize() - 1;
        heap.get(0) = heap.get(last);
        heap.removeAt(last);
        if (heap.getSize() > 0) siftDown(0);
        return top;
    }

    bool remove(T* item) {
        for (int i = 0; i < heap.getSize(); i++) {
            if (heap.get(i) == item) {
                int last = heap.getSize() - 1;
                heap.get(i) = heap.get(last);
                heap.removeAt(last);
                if (i < heap.getSize()) {
                    siftUp(i);
                    siftDown(i);
                }
                return true;
            }
        }
        return false;
    }

    int getSize() {
        return heap.getSize();
    }
    // get the item at a position of the heap array, used for printing
    T* getAt(int index)
    {
        return heap.get(index);
    }
};

#endif