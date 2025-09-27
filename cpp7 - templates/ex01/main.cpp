#include <iostream>
#include <string>
#include "iter.hpp"

// Function to print an element
template<typename T>
void print(T const& element)
{
	std::cout << element << " ";
}

// Function to double numeric values
template<typename T>
void doubleValue(T& element)
{
	element *= 2;
}

// Function to make strings uppercase
void toUpper(char& c)
{
	if (c >= 'a' && c <= 'z')
		c = c - 'a' + 'A';
}

int main()
{
	std::cout << "=== Testing iter function template ===" << std::endl;
	
	std::cout << "\nTest 1: Integer array with print function template" << std::endl;
	int intArray[] = {1, 2, 3, 4, 5};
	std::size_t intSize = sizeof(intArray) / sizeof(intArray[0]);
	std::cout << "Original array: ";
	::iter(intArray, intSize, print<int>);
	std::cout << std::endl;

	std::cout << "\nTest 2: Double array with doubleValue function template" << std::endl;
	double doubleArray[] = {1.5, 2.5, 3.5, 4.5};
	std::size_t doubleSize = sizeof(doubleArray) / sizeof(doubleArray[0]);
	std::cout << "Original array: ";
	::iter(doubleArray, doubleSize, print<double>);
	std::cout << std::endl;
	::iter(doubleArray, doubleSize, doubleValue<double>);
	std::cout << "After doubling: ";
	::iter(doubleArray, doubleSize, print<double>);
	std::cout << std::endl;

	std::cout << "\nTest 3: Character array with regular function" << std::endl;
	char charArray[] = {'h', 'e', 'l', 'l', 'o'};
	std::size_t charSize = sizeof(charArray) / sizeof(charArray[0]);
	std::cout << "Original chars: ";
	::iter(charArray, charSize, print<char>);
	std::cout << std::endl;
	::iter(charArray, charSize, toUpper);
	std::cout << "After toUpper: ";
	::iter(charArray, charSize, print<char>);
	std::cout << std::endl;
	
	return 0;
}
