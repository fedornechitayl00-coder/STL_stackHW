#include <iostream>
#include <string>
#include <stack>
#include <sstream>  //помогает с помощью 'std::istringstream iss' читать строку по словам/символам через пробелы, 
//тоесть в ("338 яблоко мороженое апрель 23") мы читаем сначала 338, курсор(который изначально стоял перед самым первым словом/числом) останавливается перед "яблоко", затем читаем яблоко, курсор останавливается перед мороженным и так далее. 
//если нужно читать не через пробел то пишется так: std::getline(iss(откуда читаем), item(куда сохраняем), ','(сюда любой нужный нам символ, который считается разделителем))
#include "WebBrowser.h"

std::string makeReversedPolishMathString(const std::string& math) {
	std::stack<char> mathOperators;  //1 + 2 * 3
	std::string result;  // 1 2 3 * + 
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
		result += mathOperators.top();
		result += " ";
		mathOperators.pop();
	}

	return result;
}

float calculateReversedPolishMathString(const std::string& RPMath) {
	std::stack<float> mathExpression;
	std::istringstream iss(RPMath);
	std::string current;


	while (iss >> current) { //while we aren`t on the end of the string
		if (current == "+" || current == "-" || current == "*" || current == "/") {
			if (mathExpression.size() < 2) return 0.0f;
			
			float right = mathExpression.top();
			mathExpression.pop();
			float left = mathExpression.top();
			mathExpression.pop();

			if (current == "+") {
				mathExpression.push(left + right);
			}
			else if (current == "-") {
				mathExpression.push(left - right);
			}
			else if (current == "*") {
				mathExpression.push(left * right);
			}
			else if (current == "/") {
				mathExpression.push(left / right);
			}

		}
		else {
			mathExpression.push(std::stof(current));  //stof - string to float
		}
	}	
	if (mathExpression.empty()) return 0.0f;
	return mathExpression.top();
}

int main() {
	std::string RPMath1 = makeReversedPolishMathString("1 + 2 * 3");
	std::string RPMath2 = makeReversedPolishMathString("(1 + 2) * 3");
	std::string RPMath3 = makeReversedPolishMathString("(8+2*5)/(1+3*2-4)");
	std::string RPMath4 = makeReversedPolishMathString("(5+3*4)/(7-3*2+9)");

	cout << "\033[0m1 + 2 * 3\n:\033[33mmaking postfix:\033[36m\n" << RPMath1 
		<< "\n\t\033[33mthe result: " << calculateReversedPolishMathString(RPMath1) << std::endl;

	cout << "\n\033[0m(1 + 2) * 3\n:\033[33mmaking postfix:\033[36m\n" << RPMath2 
		<< "\n\t\033[33mthe result: " << calculateReversedPolishMathString(RPMath2) << std::endl;

	cout << "\n\033[0m(8+2*5)/(1+3*2-4)\n:\033[33mmaking postfix:\033[36m\n" << RPMath3
		<< "\n\t\033[33mthe result: " << calculateReversedPolishMathString(RPMath3) << "\033[0m\n";

	cout << "\n\033[0m(5+3*4)/(7-3*2+9)\n:\033[33mmaking postfix:\033[36m\n" << RPMath4
		<< "\n\t\033[33mthe result: " << calculateReversedPolishMathString(RPMath4) << "\033[0m\n";

	//WebBrowser browser;
	//browser.visit("https://example1.com");
	//browser.visit("https://example2.com");
	//browser.visit("https://example3.com");

	//std::cout << "\033[0mfrom:\t\t" << browser.currentURL() << "\033[36m\nback at:\t" << browser.back();
	//std::cout << "\n\n\033[0mfrom:\t\t" << browser.currentURL() << "\n\033[33mforward to:\t" << browser.forward();

	//browser.visit("https://example4.com");
	//browser.visit("https://example5.com");
	//browser.visit("https://example6.com");
	//browser.visit("https://example7.com");
	//browser.visit("https://example8.com");
	//browser.visit("https://example9.com");
	//browser.visit("https://example10.com");
	//browser.visit("https://example11.com");

	//std::cout << "\n\n\033[0mfrom:\t\t" << browser.currentURL() << "\n\033[36mback at:\t" << browser.back();
	//std::cout << "\n\n\033[0mfrom:\t\t" << browser.currentURL() << "\n\033[36mback at:\t" << browser.back();
	//std::cout << "\n\n\033[0mfrom:\t\t" << browser.currentURL() << "\n\033[36mback at:\t" << browser.back();
	//std::cout << "\n\n\033[0mfrom:\t\t" << browser.currentURL() << "\n\033[33mforward to:\t" << browser.forward() << "\033[0m";

	return 0;
}

