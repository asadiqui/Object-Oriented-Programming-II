#include <iostream>
#include <string>
#include "Array.hpp"

// Helper function to print array contents
template<typename T>
void printArray(const Array<T>& arr, const std::string& name)
{
	std::cout << name << " (size " << arr.size() << "): ";
	for (unsigned int i = 0; i < arr.size(); i++)
	{
		std::cout << arr[i] << " ";
	}
	std::cout << std::endl;
}

int main()
{
	std::cout << "=== Testing Array class template ===" << std::endl;

	try
	{
		std::cout << "\n--- Test 1: Empty array construction ---" << std::endl;
		Array<int> emptyArray;
		std::cout << "Empty array size: " << emptyArray.size() << std::endl;

		std::cout << "\n--- Test 2: Array construction with default initialization ---" << std::endl;
		Array<int> intArray(5);
		std::cout << "Int array size: " << intArray.size() << std::endl;
		std::cout << "Default initialized values: ";
		for (unsigned int i = 0; i < intArray.size(); i++)
		{
			std::cout << intArray[i] << " ";
		}
		std::cout << std::endl;
		
		// Modify elements for further tests
		for (unsigned int i = 0; i < intArray.size(); i++)
		{
			intArray[i] = (i + 1) * 10;
		}
		printArray(intArray, "Modified int array");

		std::cout << "\n--- Test 3: Copy constructor ---" << std::endl;
		Array<int> copyArray(intArray);
		copyArray[0] = 999;
		std::cout << "After modifying copy[0] = 999:" << std::endl;
		printArray(intArray, "Original array");
		printArray(copyArray, "Copy array");

		std::cout << "\n--- Test 4: Assignment operator ---" << std::endl;
		Array<int> assignedArray;
		assignedArray = intArray;
		assignedArray[1] = 888;
		std::cout << "After modifying assigned[1] = 888:" << std::endl;
		printArray(intArray, "Original array");
		printArray(assignedArray, "Assigned array");

		std::cout << "\n--- Test 5: Const array access ---" << std::endl;
		const Array<int>& constRef = intArray;
		std::cout << "Reading from const array: ";
		for (unsigned int i = 0; i < constRef.size(); i++)
		{
			std::cout << constRef[i] << " ";
		}
		std::cout << std::endl;

		std::cout << "\n--- Test 6: Exception handling ---" << std::endl;
		// Test with empty array
		try
		{
			std::cout << "Attempting to access emptyArray[0]..." << std::endl;
			std::cout << emptyArray[0] << std::endl;
		}
		catch (const std::exception& e)
		{
			std::cout << "Exception caught: out of bounds access on empty array" << std::endl;
		}
		// Test with non-empty array
		try
		{
			std::cout << "Attempting to access intArray[100]..." << std::endl;
			std::cout << intArray[100] << std::endl;
		}
		catch (const std::exception& e)
		{
			std::cout << "Exception caught: out of bounds access" << std::endl;
		}

		std::cout << "\n=== All tests completed successfully! ===" << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "Unexpected exception caught: " << e.what() << std::endl;
		return 1;
	}

	return 0;
}
