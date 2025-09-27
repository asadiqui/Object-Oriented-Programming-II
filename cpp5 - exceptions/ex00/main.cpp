#include "Bureaucrat.hpp"
#include <iostream>

int main() {
	std::cout << "=== Testing Bureaucrat Class ===" << std::endl;

	try {
		std::cout << "\n1. Testing valid bureaucrats:" << std::endl;
		Bureaucrat john("John", 1);
		Bureaucrat jane("Jane", 150);
		Bureaucrat bob("Bob", 75);
		
		std::cout << john << std::endl;
		std::cout << jane << std::endl;
		std::cout << bob << std::endl;

		std::cout << "\n2. Testing grade increment/decrement:" << std::endl;
		bob.incrementGrade(); // 75 -> 74
		std::cout << "After increment: " << bob << std::endl;
		
		bob.decrementGrade(); // 74 -> 75
		std::cout << "After decrement: " << bob << std::endl;

		std::cout << "\n3. Testing copy constructor and assignment:" << std::endl;
		Bureaucrat copyBob(bob);
		std::cout << "Copy of Bob: " << copyBob << std::endl;
		
		Bureaucrat assigned("Temp", 100);
		assigned = bob;
		std::cout << "Assigned from Bob: " << assigned << std::endl;

	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	try {
		std::cout << "\n4. Testing grade too high exception (constructor):" << std::endl;
		Bureaucrat invalid("Invalid", 0);
	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	try {
		std::cout << "\n5. Testing grade too low exception (constructor):" << std::endl;
		Bureaucrat invalid("Invalid", 151);
	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	try {
		std::cout << "\n6. Testing increment exception:" << std::endl;
		Bureaucrat topBureaucrat("Top", 1);
		std::cout << "Before increment: " << topBureaucrat << std::endl;
		topBureaucrat.incrementGrade(); // This should throw
	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	try {
		std::cout << "\n7. Testing decrement exception:" << std::endl;
		Bureaucrat bottomBureaucrat("Bottom", 150);
		std::cout << "Before decrement: " << bottomBureaucrat << std::endl;
		bottomBureaucrat.decrementGrade(); // This should throw
	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n=== All tests completed ===" << std::endl;
	return 0;
}