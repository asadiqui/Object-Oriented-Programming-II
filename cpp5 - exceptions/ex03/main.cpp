#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "Intern.hpp"
#include <iostream>

int main() {
	std::cout << "=== Testing Intern Class and Form Creation ===" << std::endl;

	Bureaucrat boss("boss", 1);
	try {
		std::cout << "\n1. Creating an Intern:" << std::endl;
		Intern someRandomIntern;
		Intern anotherIntern;

		std::cout << "Intern created successfully (no output expected)" << std::endl;

		std::cout << "\n2. Testing valid form creation:" << std::endl;
		
		AForm* shrubForm = someRandomIntern.makeForm("shrubbery creation", "home");
		std::cout << "Created form: " << *shrubForm << std::endl;
		boss.signForm(*shrubForm);
		boss.executeForm(*shrubForm);

		AForm* robotForm = someRandomIntern.makeForm("robotomy request", "Bender");
		std::cout << "Created form: " << *robotForm << std::endl;
		
		AForm* pardonForm = someRandomIntern.makeForm("presidential pardon", "Arthur Dent");
		std::cout << "Created form: " << *pardonForm << std::endl;

		delete shrubForm;
		delete robotForm;
		delete pardonForm;

	} catch (std::exception& e) {
		std::cout << "Exception caught in main try block: " << e.what() << std::endl;
	}

	std::cout << "\n3. Testing invalid form creation:" << std::endl;
	
	try {
		Intern testIntern;
		std::cout << "   a) Testing completely invalid form name:" << std::endl;
		AForm* invalidForm = testIntern.makeForm("invalid form", "target");
		delete invalidForm;	//
	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	try {
		Intern testIntern;
		std::cout << "\n   b) Testing empty form name:" << std::endl;
		AForm* emptyForm = testIntern.makeForm("", "target");
		delete emptyForm;	//
	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n4. Testing different target names:" << std::endl;
	try {
		Intern testIntern;
		
		AForm* emptyTarget = testIntern.makeForm("shrubbery creation", "");
		std::cout << "Form with empty target: " << *emptyTarget << std::endl;
		boss.signForm(*emptyTarget);
		boss.executeForm(*emptyTarget);

		AForm* longTarget = testIntern.makeForm("robotomy request", "Very Long Target Name With Spaces");
		std::cout << "Form with long target: " << *longTarget << std::endl;
		
		AForm* specialTarget = testIntern.makeForm("presidential pardon", "Target_With-Special.Characters123");
		std::cout << "Form with special chars: " << *specialTarget << std::endl;
		
		delete emptyTarget;
		delete longTarget;
		delete specialTarget;
		
	} catch (std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n=== All tests completed ===" << std::endl;
	return 0;
}
