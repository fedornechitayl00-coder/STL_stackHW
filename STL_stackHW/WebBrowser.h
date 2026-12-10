#pragma once
#include <string>
#include "MyStack.h"

//template <size_t maxHistorySize = 10>
class WebBrowser
{
protected:
	MyStack<std::string, 10> currentHistory;
	MyStack<std::string, 10> forwardStack;
	void delOldestPage(MyStack<std::string, 10>& historyStack);
public:
	void visit(const std::string& url); //додає новий URL в історію
	std::string back(); //повертається до попереднього сайту, зберігаючи поточний у стек "вперед"
	std::string forward(); //переходить до наступного сайту з використанням стека "вперед"
	std::string currentURL()const;
};

