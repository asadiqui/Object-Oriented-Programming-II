#include "RPN.hpp"
#include <sstream>
#include <stdexcept>
#include <cctype>

// ocf

RPN::RPN() {}

RPN::RPN(const RPN &other) : _st(other._st) {}

RPN &RPN::operator=(const RPN &other) {
	if (this != &other) {
		_st = other._st;
	}
	return *this;
}

RPN::~RPN() {}

// static methods

bool RPN::isOperator(char c) {
	return c=='+'||c=='-'||c=='*'||c=='/';
}


long long RPN::applyOp(long long a, long long b, char op) {
	switch(op) {
		case '+': return a + b;
		case '-': return a - b;
		case '*': return a * b;
		case '/': if (b == 0) throw std::runtime_error("Error"); return a / b;
	}
	throw std::runtime_error("Error");
}

// member function

long long RPN::evaluate(const std::string &expr) {
	std::istringstream iss(expr);
	std::string token;

	while (iss >> token) {
		if (token.size() == 1 && isOperator(token[0])) {
			if (_st.size() < 2)
				throw std::runtime_error("Error");
			long long b = _st.top();	_st.pop();
			long long a = _st.top();	_st.pop();
			long long r = applyOp(a, b, token[0]);
			_st.push(r);
		} else {
			if (token.size()!=1 || !std::isdigit(static_cast<unsigned char>(token[0])))
				throw std::runtime_error("Error");
			long long v = token[0]-'0';
			_st.push(v);
		}
	}
	if (_st.size()!=1) throw std::runtime_error("Error");
	long long res = _st.top();
	return res;
}
