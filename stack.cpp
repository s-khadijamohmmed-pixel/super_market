
template <class T>
class Stack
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

    Node* top;
    int size;

public:

    Stack()
    {
        top = nullptr;
        size = 0;
    }

    ~Stack()
    {
        while (!isEmpty())
        {
            pop();
        }
    }

    void push(T value)
    {
        Node* newNode = new Node(value);

        newNode->next = top;
        top = newNode;

        size++;
    }

    T pop()
    {
        if (isEmpty())
        {
            return T();
        }

        Node* temp = top;
        T value = temp->data;

        top = top->next;

        delete temp;
        size--;

        return value;
    }

    T* peek()
    {
        if (isEmpty())
        {
            return nullptr;
        }

        return &(top->data);
    }

    bool isEmpty()
    {
        return top == nullptr;
    }

    int getSize()
    {
        return size;
    }
};

