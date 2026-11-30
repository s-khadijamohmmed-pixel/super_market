#pragma once
#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H


template  <typename T>

class DynamicArray
{
private:
	T* data;
	int size;
	int capacity;

public:
	DynamicArray()
	{
		capacity = 4;
		size = 0;
		data = new T[capacity];

	}
	~DynamicArray()
	{
		delete[] data;
	}

	void add(const T& item)
	{
		if (size == capacity)
		{
			capacity = capacity * 2;
			T* bigger = new T[capacity];
			for (int i = 0; i < size; i++)
				bigger[i] = data[i];
			delete[] data;
			data = bigger;
		}
		data[size] = item;
		size++;
	}

	T& get(int index)
	{
		return data[index];
	}


	void removeAt(int index)
	{
		for (int i = index; i < size - 1; i++)
			data[i] = data[i + 1];
		size--;

	}

	int getSize()
	{
		return size;
	}
};
#endif


