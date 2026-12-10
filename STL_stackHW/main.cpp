#include <iostream>
#include <string>
#include <stack>
#include "WebBrowser.h"

std::string makePolishMathString(std::string math) {
	std::stack<char> mathOperators;  //1 * 2 + 3
	std::string result;  // 1 2 3 + *
	for (int i = 0; i < math.length(); i++) {
		if (isdigit(math[i])) {
			result += math[i];
			result += " ";
		}
		else if (math[i] == '(') {
			mathOperators.push(math[i]);
		}
		else if (math[i] == ')') {
			while (!mathOperators.empty() && mathOperators.top() != '(') {
				result += mathOperators.top();
				result += " ";
				mathOperators.pop();
			}
			if (!mathOperators.empty() && mathOperators.top() == '(') mathOperators.pop();
		}
		else if (math[i] == '+' || math[i] == '-' || math[i] == '*' || math[i] == '/') {
			if (mathOperators.empty()) mathOperators.push(math[i]);
			else {
				char top = mathOperators.top();
				if ((top == '*' || top == '/') && (math[i] == '+' || math[i] == '-')) {
					result += top;
					result += " ";
					mathOperators.pop();
					mathOperators.push(math[i]);
				}
				else {
					mathOperators.push(math[i]);
				}
			}
		}
	}
	while (!mathOperators.empty()) {
		result += " ";
		result += mathOperators.top();
		result += " ";
		mathOperators.pop();
	}
	return result;
}

int main() {
	/*cout << "\033[34m 1 + 2 * 3\n:\033[33mmaking postfix:\033[36m\n" << makePolishMathString("1 + 2 * 3") << std::endl;
		cout << "\n\033[34m 1 * 2 + 3\n:\033[33mmaking postfix:\033[36m\n" << makePolishMathString("1 * 2 + 3") << std::endl;
		cout << "\n\033[34m (1 + 2) * 3\n:\033[33mmaking postfix:\033[36m\n" << makePolishMathString("(1 + 2) * 3") << std::endl;*/

	WebBrowser browser;
	browser.visit("https://example1.com");
	browser.visit("https://example2.com");
	browser.visit("https://example3.com");

	std::cout << "from:" << browser.currentURL() << "back at:" << browser.back();
	std::cout << "from:" << browser.currentURL() << "forward to:" << browser.forward();


	return 0;
}

