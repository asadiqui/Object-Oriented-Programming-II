#ifndef BUREAUCRAT_HPP
#define BUREAUCRAT_HPP

#include <string>
#include <iostream>
#include <exception>

class AForm;

class Bureaucrat {
	private:
		const std::string _name;
		int _grade;
		void validateGrade(int grade) const;
	public:
	// canonical form
		Bureaucrat();
		Bureaucrat(const std::string name, int grade);
		Bureaucrat(const Bureaucrat& other);
		Bureaucrat& operator=(const Bureaucrat& other);
		~Bureaucrat();
	// getters
		const std::string getName() const ;
		int getGrade() const;
	// grade manipulation
		void incrementGrade();
		void decrementGrade();
	// form operations
		void signForm(AForm& form);
		void executeForm(const AForm& form);
	// exceptions
		class GradeTooHighException : public std::exception {
			virtual const char* what() const throw();
		};
		class GradeTooLowException : public std::exception {
			virtual const char* what() const throw();
		};
};
std::ostream& operator<<(std::ostream& os, const Bureaucrat& toInsert);

#endif