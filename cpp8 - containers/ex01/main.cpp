#include "Span.hpp"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

int main()
{
	std::cout << "=== Testing subject example ===" << std::endl;
	try
	{
		Span sp = Span(5);
		sp.addNumber(6);
		sp.addNumber(3);
		sp.addNumber(17);
		sp.addNumber(9);
		sp.addNumber(11);
		std::cout << "Shortest span: " << sp.shortestSpan() << std::endl;
		std::cout << "Longest span: " << sp.longestSpan() << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Testing range addition with vector ===" << std::endl;
	try
	{
		Span sp(10);
		std::vector<int> vec;
		for (int i = 0; i < 8; ++i)
			vec.push_back(i * 10);

		sp.addNumbers(vec.begin(), vec.end());
		std::cout << "Added " << sp.size() << " numbers using range addition" << std::endl;
		std::cout << "Shortest span: " << sp.shortestSpan() << std::endl;
		std::cout << "Longest span: " << sp.longestSpan() << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Testing exceptions ===" << std::endl;
	// empty span
	try
	{
		Span empty(5);
		std::cout << "Trying to get shortest span of empty container..." << std::endl;
		empty.shortestSpan();
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	// single element span
	try
	{
		Span single(5);
		single.addNumber(42);
		std::cout << "Trying to get longest span with single element..." << std::endl;
		single.longestSpan();
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	// adding too many elements
	try
	{
		Span small(2);
		small.addNumber(1);
		small.addNumber(2);
		std::cout << "Trying to add third element to span of size 2..." << std::endl;
		small.addNumber(3);
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Testing edge cases ===" << std::endl;
	try
	{
		// negative numbers
		Span negativeSpan(5);
		negativeSpan.addNumber(-10);
		negativeSpan.addNumber(-5);
		negativeSpan.addNumber(0);
		negativeSpan.addNumber(5);
		negativeSpan.addNumber(10);

		std::cout << "With negative numbers:" << std::endl;
		std::cout << "Shortest span: " << negativeSpan.shortestSpan() << std::endl;
		std::cout << "Longest span: " << negativeSpan.longestSpan() << std::endl;

		// duplicate numbers
		Span duplicateSpan(4);
		duplicateSpan.addNumber(5);
		duplicateSpan.addNumber(5);
		duplicateSpan.addNumber(10);
		duplicateSpan.addNumber(10);

		std::cout << "With duplicate numbers:" << std::endl;
		std::cout << "Shortest span: " << duplicateSpan.shortestSpan() << std::endl;
		std::cout << "Longest span: " << duplicateSpan.longestSpan() << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Testing with 10,000 numbers ===" << std::endl;
	try
	{
		const unsigned int SIZE = 10000;
		Span largeSpan(SIZE);
		
		std::srand(std::time(0));

		std::vector<int> randomNumbers;
		for (unsigned int i = 0; i < SIZE; ++i)
		{
			randomNumbers.push_back(std::rand() % 100000);
		}
		
		largeSpan.addNumbers(randomNumbers.begin(), randomNumbers.end());
		
		std::cout << "Added " << largeSpan.size() << " random numbers" << std::endl;
		std::cout << "Shortest span: " << largeSpan.shortestSpan() << std::endl;
		std::cout << "Longest span: " << largeSpan.longestSpan() << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	return 0;
}
