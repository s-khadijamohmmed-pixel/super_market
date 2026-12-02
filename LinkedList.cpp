
#pragma once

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
            next = nullptr;
        }
    };

    Node* head;

public:
    LinkedList()
    {
        head = nullptr;
    }

    ~LinkedList()
    {
        while (head != nullptr)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void insertFirst(T value)
    {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    void insertLast(T value)
    {
        Node* newNode = new Node(value);

        if (head == nullptr)
        {
            head = newNode;
            return;
        }

        Node* temp = head;

        while (temp->next != nullptr)
            temp = temp->next;

        temp->next = newNode;
    }

    void deleteFirst()
    {
        if (head == nullptr)
            return;

        Node* temp = head;
        head = head->next;
        delete temp;
    }

    bool isEmpty()
    {
        return head == nullptr;
    }
};
