#ifndef INTERN_HPP
#define INTERN_HPP

#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

class Intern {
	public:
		// Orthodox Canonical Form
		Intern();
		Intern(const Intern& other);
		Intern& operator=(const Intern& other);
		~Intern();
		
		// Form creation
		AForm* makeForm(const std::string& formName, const std::string& target);
		
		// Form creation functions
		AForm* createShrubberyCreationForm(const std::string& target);
		AForm* createRobotomyRequestForm(const std::string& target);
		AForm* createPresidentialPardonForm(const std::string& target);
		
		// Exception
		class UnknownFormException : public std::exception {
		public:
			virtual const char* what() const throw();
		};
};

#endif
