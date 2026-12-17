#ifndef QUEUE_H
#define QUEUE_H


template <typename T>
class Queue
{
private:
	struct Node {
		T* item;
		Node* next;
		Node* prev;

	};
	Node* head;
	Node* tail;
	int size;

public:
	Queue()
	{
		head = 0;
		tail = 0;
		size = 0;

	}

	~Queue()
	{
		while (head != 0)
		{
			Node* temp = head;
			head = head->next;
			delete temp;
		}
	}

	void enqueue(T* item)
	{
		Node* n = new Node;
		n->item = item;
		n->next = 0;
		n->prev = tail;
		if (tail != 0)
			tail->next = n;
		else
			head = n;
		tail = n;
		size++;
	}

	T* dequeue()
	{
		if (head == 0) return 0;
		Node* temp = head;
		T* item = temp->item ;
		head = head-> next;
		if (head != 0)
			head->prev = 0;
		else
			tail = 0;
		delete temp;
		size--;
		return item;

	}
	T* peek()
	{
		if (head == 0) return 0;
		return head->item ;
	}
	bool remove(T* item)
	{
		Node* curr = head;
		while (curr != 0)
		{
		if (curr->item == item)
			{
			if (curr->prev != 0)
					curr->prev->next = curr->next;
			else
					head = curr->next;
				if (curr->next != 0)
					curr->next->prev = curr->prev;
			else
					tail = curr->prev;
			delete curr;
				size--;
				return true;
			}
			curr = curr->next;
		}
		return false;
	}

	int getSize()
	{
		return size;
	}

	// get the customer at a position (0 = front), used for printing
	T* getAt(int index)
	{
		Node* cur = head;
		for (int i = 0; i < index && cur != 0; i++)
			cur = cur->next;
		if (cur == 0)
			return 0;
		return cur->item;
	}
};

#endif