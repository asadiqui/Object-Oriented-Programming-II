#include "Functions.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

Base* generate(void) {
	static bool seeded = false;
	if (!seeded) {
		std::srand(std::time(0));
		seeded = true;
	}
	
	int random = std::rand() % 3;
	
	switch (random) {
		case 0:
			return new A();
		case 1:
			return new B();
		case 2:
			return new C();
		default:
			return new A();
	}
}

void identify(Base* p) {
	if (!p) {
		std::cout << "NULL pointer" << std::endl;
		return;
	}
	
	if (dynamic_cast<A*>(p) != 0) {
		std::cout << "A" << std::endl;
	}
	else if (dynamic_cast<B*>(p) != 0) {
		std::cout << "B" << std::endl;
	}
	else if (dynamic_cast<C*>(p) != 0) {
		std::cout << "C" << std::endl;
	}
	else {
		std::cout << "Unknown type" << std::endl;
	}
}

void identify(Base& p) {
	try {
		(void)dynamic_cast<A&>(p);
		std::cout << "A" << std::endl;
		return;
	}
	catch (const std::exception&) {
	}
	
	try {
		(void)dynamic_cast<B&>(p);
		std::cout << "B" << std::endl;
		return;
	}
	catch (const std::exception&) {
	}
	
	try {
		(void)dynamic_cast<C&>(p);
		std::cout << "C" << std::endl;
		return;
	}
	catch (const std::exception&) {
		std::cout << "Unknown type" << std::endl;
	}
}
