#include "Span.hpp"
#include <climits>
#include <algorithm>

// ocf
Span::Span() : _maxSize(0) {
}
Span::Span(unsigned int N) : _maxSize(N) {
	_numbers.reserve(N);
}
Span::Span(const Span& other) : _maxSize(other._maxSize), _numbers(other._numbers) {
}
Span& Span::operator=(const Span& other) {
	if (this != &other) {
		_maxSize = other._maxSize;
		_numbers = other._numbers;
	}
	return *this;
}
Span::~Span() {
}

// member functions
void Span::addNumber(int number) {
	if (_numbers.size() >= _maxSize)
		throw SpanFullException();
	_numbers.push_back(number);
}
unsigned int Span::shortestSpan() const {
	if (_numbers.size() < 2)
		throw NoSpanException();

	std::vector<int> sorted(_numbers);
	std::sort(sorted.begin(), sorted.end());

	unsigned int shortest = UINT_MAX;
	for (size_t i = 1; i < sorted.size(); ++i)
	{
		unsigned int span = static_cast<unsigned int>(sorted[i] - sorted[i - 1]);
		if (span < shortest)
			shortest = span;
	}
	return shortest;
}
unsigned int Span::longestSpan() const {
	if (_numbers.size() < 2)
		throw NoSpanException();

	std::vector<int>::const_iterator minIt = std::min_element(_numbers.begin(), _numbers.end());
	std::vector<int>::const_iterator maxIt = std::max_element(_numbers.begin(), _numbers.end());

	return static_cast<unsigned int>(*maxIt - *minIt);
}

// getters
unsigned int Span::size() const {
	return _numbers.size();
}
unsigned int Span::maxSize() const {
	return _maxSize;
}

// exceptions
const char* Span::SpanFullException::what() const throw() {
	return "Span is already full, cannot add more numbers";
}
const char* Span::NoSpanException::what() const throw() {
	return "Cannot calculate span: need at least 2 numbers";
}
