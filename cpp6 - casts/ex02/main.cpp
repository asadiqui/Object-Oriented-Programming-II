#include <iostream>
#include "Base.hpp"
#include "Functions.hpp"

int main() {
	std::cout << "=== Dynamic Cast Type Identification Test ===" << std::endl;
	
	// Test with known types
	std::cout << "\n--- Testing with known types ---" << std::endl;
	A a;
	B b;
	C c;
	Base* basePtr;
	
	std::cout << "Type A object:" << std::endl;
	basePtr = &a;
	std::cout << "  identify(Base* p): ";
	identify(basePtr);
	std::cout << "  identify(Base& p): ";
	identify(a);
	
	std::cout << "Type B object:" << std::endl;
	basePtr = &b;
	std::cout << "  identify(Base* p): ";
	identify(basePtr);
	std::cout << "  identify(Base& p): ";
	identify(b);
	
	std::cout << "Type C object:" << std::endl;
	basePtr = &c;
	std::cout << "  identify(Base* p): ";
	identify(basePtr);
	std::cout << "  identify(Base& p): ";
	identify(c);

	// Test edge cases
	std::cout << "\n--- Testing edge cases ---" << std::endl;
	std::cout << "NULL pointer test:" << std::endl;
	std::cout << "  identify(Base* p): ";
	identify(static_cast<Base*>(0));

	std::cout << "Base object (not A, B, or C):" << std::endl;
	Base baseObj;
	std::cout << "  identify(Base* p): ";
	identify(&baseObj);
	std::cout << "  identify(Base& p): ";
	identify(baseObj);
	
	std::cout << "\n=== Test Complete ===" << std::endl;
	
	return 0;
}
