#include "easyfind.hpp"
#include <iostream>
#include <vector>
#include <list>
#include <deque>

int main()
{
	std::cout << "=== Testing easyfind with std::vector ===" << std::endl;
	
	// Test with vector
	std::vector<int> vec;
	vec.push_back(1);
	vec.push_back(2);
	vec.push_back(3);
	vec.push_back(4);
	vec.push_back(5);
	
	try
	{
		std::vector<int>::iterator it = easyfind(vec, 3);
		std::cout << "Found element 3 at position: " << std::distance(vec.begin(), it) << std::endl;
		std::cout << "Value at iterator: " << *it << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	try
	{
		std::vector<int>::iterator it = easyfind(vec, 10);
		std::cout << "Found element 10 at position: " << std::distance(vec.begin(), it) << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	std::cout << "\n=== Testing easyfind with std::list ===" << std::endl;
	
	// Test with list
	std::list<int> lst;
	lst.push_back(10);
	lst.push_back(20);
	lst.push_back(30);
	lst.push_back(40);
	
	try
	{
		std::list<int>::iterator it = easyfind(lst, 20);
		std::cout << "Found element 20 at position: " << std::distance(lst.begin(), it) << std::endl;
		std::cout << "Value at iterator: " << *it << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	try
	{
		easyfind(lst, 100);
		std::cout << "Found element 100 in list" << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	std::cout << "\n=== Testing easyfind with std::deque ===" << std::endl;
	
	// Test with deque
	std::deque<int> deq;
	deq.push_back(100);
	deq.push_back(200);
	deq.push_back(300);
	
	try
	{
		std::deque<int>::iterator it = easyfind(deq, 200);
		std::cout << "Found element 200 at position: " << std::distance(deq.begin(), it) << std::endl;
		std::cout << "Value at iterator: " << *it << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	std::cout << "\n=== Testing with empty container ===" << std::endl;
	
	std::vector<int> empty_vec;
	try
	{
		easyfind(empty_vec, 1);
		std::cout << "Found element 1 in empty vector" << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	return 0;
}
