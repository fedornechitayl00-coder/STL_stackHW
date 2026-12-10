#include "WebBrowser.h"

void WebBrowser::delOldestPage(MyStack<std::string, 10>& historyStack)
{
	if (historyStack.isEmpty()) return;
	
	MyStack<std::string, 10> tmp;
	while (!historyStack.isEmpty()) {
		tmp.push(historyStack.top());
		historyStack.pop();
	}

	tmp.pop(); //delete the oldest page

	while (!tmp.isEmpty()) {
		historyStack.push(tmp.top());
		tmp.pop();
	}
}

void WebBrowser::visit(const std::string& url)
{
	if (currentHistory.size() >= 10) {
		delOldestPage(currentHistory);
	}
	currentHistory.push(url);

	while (!forwardStack.isEmpty()) {
		forwardStack.pop();
	}
}

std::string WebBrowser::back()
{
	if (currentHistory.size() > 1 ) {
		if (forwardStack.size() >= 10) {
			delOldestPage(forwardStack);
		}
		forwardStack.push(currentHistory.top());
		currentHistory.pop();
		return currentHistory.top();
	}
	else {
		throw "no previous page";
	}
}

std::string WebBrowser::forward()
{
	if (!forwardStack.isEmpty()) {
		if (currentHistory.size() >= 10) {
			delOldestPage(currentHistory);
		}
		currentHistory.push(forwardStack.top());
		forwardStack.pop();
		return currentHistory.top();
	}
	else {
		throw "forward stack is empty";
	}
}

std::string WebBrowser::currentURL() const
{
	if (currentHistory.isEmpty()) throw "no current page";
	return currentHistory.top();
}
