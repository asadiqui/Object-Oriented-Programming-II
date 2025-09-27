#ifndef RPN_HPP
#define RPN_HPP

#include <string>
#include <stack>

class RPN {
private:
	// stack
	std::stack<long long> _st;
	// static methods
	static bool isOperator(char c);
	static long long applyOp(long long a, long long b, char op);
public:
	// ocf
	RPN();
	RPN(const RPN &other);
	RPN &operator=(const RPN &other);
	~RPN();
	// member function
	long long evaluate(const std::string &expr);
};

#endif
