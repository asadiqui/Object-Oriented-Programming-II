#include "Bureaucrat.hpp"
#include "Form.hpp"
#include <iostream>

int main() {
	std::cout << "=== Testing Bureaucrat and Form Classes ===" << std::endl;

	try {
		std::cout << "\n1. Testing Form creation:" << std::endl;
		Form taxForm("Tax Form", 50, 25);
		Form permitForm("Building Permit", 75, 50);
		
		std::cout << taxForm << std::endl;
		std::cout << permitForm << std::endl;

		std::cout << "\n2. Testing Bureaucrat creation:" << std::endl;
		Bureaucrat alice("Alice", 30);
		Bureaucrat bob("Bob", 80);
		Bureaucrat charlie("Charlie", 100);
		
		std::cout << alice << std::endl;
		std::cout << bob << std::endl;
		std::cout << charlie << std::endl;

		std::cout << "\n3. Testing successful form signing:" << std::endl;
		alice.signForm(taxForm);
		alice.signForm(permitForm);
		
		std::cout << "\nAfter signing:" << std::endl;
		std::cout << taxForm << std::endl;
		std::cout << permitForm << std::endl;

		std::cout << "\n4. Testing failed form signing:" << std::endl;
		Form executiveForm("Executive Order", 5, 1);
		std::cout << executiveForm << std::endl;
		
		bob.signForm(executiveForm);
		charlie.signForm(executiveForm);

		std::cout << "\n5. Testing form copy:" << std::endl;
		Form copyTaxForm(taxForm);
		std::cout << "Copy of tax form: " << copyTaxForm << std::endl;

	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	try {
		std::cout << "\n6. Testing Form creation with invalid grades:" << std::endl;
		Form invalidForm1("Invalid1", 0, 50);
	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	try {
		Form invalidForm2("Invalid2", 50, 151);
	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	try {
		std::cout << "\n7. Testing direct form signing with beSigned():" << std::endl;
		Form directForm("Direct Form", 40, 20);
		Bureaucrat manager("Manager", 35);
		Bureaucrat intern("Intern", 45);
		
		std::cout << "Before signing: " << directForm << std::endl;
		
		directForm.beSigned(manager);
		std::cout << "After manager signs: " << directForm << std::endl;
		
		Form anotherForm("Another Form", 40, 20);
		anotherForm.beSigned(intern);
		
	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n=== All tests completed ===" << std::endl;
	return 0;
}