#include <iostream>
using namespace std;

template <class T>
class LinkedList
{
private:
    struct Node
    {
        T data;
        Node* next;

        Node(T value)
        {
            data = value;
            next = NULL;
        }
    };

    Node* head;
    int count;

public:
    LinkedList()
    {
        head = NULL;
        count = 0;
    }

    ~LinkedList()
    {
        clear();
    }

    void insertFirst(T value)
    {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        count++;
    }

    void insertLast(T value)
    {
        Node* newNode = new Node(value);

        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            Node* temp = head;

            while (temp->next != NULL)
                temp = temp->next;

            temp->next = newNode;
        }

        count++;
    }

    void insertAt(T value, int position)
    {
        if (position < 0 || position > count)
            return;

        if (position == 0)
        {
            insertFirst(value);
            return;
        }

        Node* temp = head;

        for (int i = 0; i < position - 1; i++)
            temp = temp->next;

        Node* newNode = new Node(value);
        newNode->next = temp->next;
        temp->next = newNode;

        count++;
    }

    void deleteFirst()
    {
        if (head == NULL)
            return;

        Node* temp = head;
        head = head->next;

        delete temp;
        count--;
    }

    void deleteLast()
    {
        if (head == NULL)
            return;

        if (head->next == NULL)
        {
            delete head;
            head = NULL;
        }
        else
        {
            Node* temp = head;

            while (temp->next->next != NULL)
                temp = temp->next;

            delete temp->next;
            temp->next = NULL;
        }

        count--;
    }

    void deleteAt(int position)
    {
        if (position < 0 || position >= count)
            return;

        if (position == 0)
        {
            deleteFirst();
            return;
        }

        Node* temp = head;

        for (int i = 0; i < position - 1; i++)
            temp = temp->next;

        Node* nodeToDelete = temp->next;
        temp->next = nodeToDelete->next;

        delete nodeToDelete;
        count--;
    }

    T& getAt(int position)
    {
        if (position < 0 || position >= count)
            return head->data;

        Node* temp = head;

        for (int i = 0; i < position; i++)
            temp = temp->next;

        return temp->data;
    }

    T& getFirst()
    {
        return head->data;
    }

    T& getLast()
    {
        Node* temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        return temp->data;
    }

    int getSize()
    {
        return count;
    }

    bool isEmpty()
    {
        return head == NULL;
    }

    void clear()
    {
        while (head != NULL)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        count = 0;
    }
};
