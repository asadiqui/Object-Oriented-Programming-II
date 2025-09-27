#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <iostream>

int main() {
	std::cout << "=== Testing Abstract Forms and Concrete Forms ===" << std::endl;

	try {
		std::cout << "\n1. Testing Bureaucrat creation:" << std::endl;
		Bureaucrat president("President", 1);
		Bureaucrat vicePresident("Vice President", 20);
		Bureaucrat manager("Manager", 50);
		Bureaucrat employee("Employee", 100);
		Bureaucrat intern("Intern", 150);
		
		std::cout << president << std::endl;
		std::cout << vicePresident << std::endl;
		std::cout << manager << std::endl;
		std::cout << employee << std::endl;
		std::cout << intern << std::endl;

		std::cout << "\n2. Testing ShrubberyCreationForm (sign: 145, exec: 137):" << std::endl;
		ShrubberyCreationForm shrubForm("home");
		std::cout << shrubForm << std::endl;
		
		employee.signForm(shrubForm);
		employee.executeForm(shrubForm);

		std::cout << "\n3. Testing RobotomyRequestForm (sign: 72, exec: 45):" << std::endl;
		RobotomyRequestForm robotForm("Bender");
		std::cout << robotForm << std::endl;
		
		manager.signForm(robotForm);
		vicePresident.executeForm(robotForm);
		
		// Try again to show randomness
		std::cout << "\n   Trying robotomy again:" << std::endl;
		vicePresident.executeForm(robotForm);

		std::cout << "\n4. Testing PresidentialPardonForm (sign: 25, exec: 5):" << std::endl;
		PresidentialPardonForm pardonForm("Arthur Dent");
		std::cout << pardonForm << std::endl;
		
		vicePresident.signForm(pardonForm);
		president.executeForm(pardonForm);

		std::cout << "\n5. Testing failed signing (insufficient grade):" << std::endl;
		PresidentialPardonForm strictForm("Ford Prefect");
		intern.signForm(strictForm);	// grade 150 cannot sign (needs 25)

		std::cout << "\n6. Testing failed execution (insufficient grade):" << std::endl;
		RobotomyRequestForm robotForm2("Marvin");
		president.signForm(robotForm2);	// President signs
		intern.executeForm(robotForm2);	// Intern cannot execute (needs 45)

		std::cout << "\n7. Testing execution of unsigned form:" << std::endl;
		ShrubberyCreationForm unsignedForm("garden");
		president.executeForm(unsignedForm); 	// Form not signed

		std::cout << "\n8. Testing form copying:" << std::endl;
		ShrubberyCreationForm originalForm("park");
		president.signForm(originalForm);
		
		ShrubberyCreationForm copyForm(originalForm);
		std::cout << "Original: " << originalForm << std::endl;
		std::cout << "Copy: " << copyForm << std::endl;
		
		president.executeForm(copyForm);	// Copy should also be signed

		std::cout << "\n=== All tests completed ===" << std::endl;
	} catch (std::exception& e) {
		std::cout << "Exception caught in main try block: " << e.what() << std::endl;
	}

	return 0;
}
