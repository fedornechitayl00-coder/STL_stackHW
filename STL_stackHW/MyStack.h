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

	bool isEmpty()const {
		return (currentSizeArray == 0);
	}

	void pop() {
		if (isEmpty()) throw "Empty stack";
		else {
			currentSizeArray--;
		}
	}

	T top()const {
		if (isEmpty()) throw "Stack is empty";
		else return stackArray[currentSizeArray - 1];
	}

	void show() {
		for (const auto& item : stackArray) {
			cout << item;
 		}
	}
};
