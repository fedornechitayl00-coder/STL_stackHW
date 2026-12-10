#pragma once
#include <iostream>

using std::cout;

template <typename T, int sizeArray>
class MyStack {
protected:
	T stackArray[sizeArray];
	int currentSizeArray = 0;
public:
	void push(const T& value) {
		if (currentSizeArray >= sizeArray) throw "Stack overflow";
		else {
			stackArray[currentSizeArray] = value;
			++currentSizeArray;
		}
	}

	int size()const {
		return currentSizeArray;
	}

	bool isEmpty()const {
		return (currentSizeArray == 0);
	}

	void pop() {
		if (isEmpty()) throw "Empty stack";
		else {
			currentSizeArray--;
		}
	}

	const T& top()const {
		if (isEmpty()) throw "Stack is empty";
		else return stackArray[currentSizeArray - 1];
	}

	void show()const {
		for (int i = 0; i < currentSizeArray; ++i) {
			cout << stackArray[i] << " ";
 		}
		cout << std::endl;
	}
};
