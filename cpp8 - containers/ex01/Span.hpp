#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <exception>
#include <algorithm>

class Span
{
private:
	unsigned int _maxSize;
	std::vector<int> _numbers;

public:
	// ocf
	Span();
	Span(unsigned int N);
	Span(const Span& other);
	Span& operator=(const Span& other);
	~Span();

	// member functions
	void addNumber(int number);
	unsigned int shortestSpan() const;
	unsigned int longestSpan() const;
	
	// getters
	unsigned int size() const;
	unsigned int maxSize() const;

	// add range of iterators
	template<typename Iterator>
	void addNumbers(Iterator begin, Iterator end);		

	// exceptions
	class SpanFullException : public std::exception
	{
	public:
		virtual const char* what() const throw();
	};
	class NoSpanException : public std::exception
	{
	public:
		virtual const char* what() const throw();
	};
};

template<typename Iterator>
void Span::addNumbers(Iterator begin, Iterator end)
{
	while (begin != end)
	{
		if (_numbers.size() >= _maxSize)
			throw SpanFullException();
		_numbers.push_back(*begin);
		++begin;
	}
}

#endif
