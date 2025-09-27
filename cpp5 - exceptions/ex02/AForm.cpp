#include "AForm.hpp"
#include "Bureaucrat.hpp"

AForm::AForm() : _name("Default Form"), _signed(false), _gradeToSign(150), _gradeToExecute(150) {}

AForm::AForm(const std::string name, int gradeToSign, int gradeToExecute) 
	: _name(name), _signed(false), _gradeToSign(gradeToSign), _gradeToExecute(gradeToExecute) {
	validateGrade(gradeToSign);
	validateGrade(gradeToExecute);
}

AForm::AForm(const AForm& other) 
	: _name(other._name), _signed(other._signed), _gradeToSign(other._gradeToSign), _gradeToExecute(other._gradeToExecute) {}

AForm& AForm::operator=(const AForm& other) {
	if (this != &other) {
		_signed = other._signed;
	}
	return *this;
}

AForm::~AForm() {}

const std::string AForm::getName() const {
	return _name;
}

bool AForm::getSigned() const {
	return _signed;
}

int AForm::getGradeToSign() const {
	return _gradeToSign;
}

int AForm::getGradeToExecute() const {
	return _gradeToExecute;
}

void AForm::validateGrade(int grade) const {
	if (grade < 1)
		throw GradeTooHighException();
	else if (grade > 150)
		throw GradeTooLowException();
}

void AForm::beSigned(const Bureaucrat& bureaucrat) {
	if (bureaucrat.getGrade() <= _gradeToSign) {
		_signed = true;
	} else {
		throw GradeTooLowException();
	}
}

const char* AForm::GradeTooHighException::what() const throw() {
	return "Form grade is too high! (minimum is 1)";
}

const char* AForm::GradeTooLowException::what() const throw() {
	return "Form grade is too low! (maximum is 150)";
}

const char* AForm::FormNotSignedException::what() const throw() {
	return "Form is not signed";
}

const char* AForm::GradeTooLowToExecuteException::what() const throw() {
	return "Bureaucrat grade is too low to execute this form";
}

std::ostream& operator<<(std::ostream& os, const AForm& form) {
	os << "Form " << form.getName() 
	   << ", signed: " << (form.getSigned() ? "yes" : "no")
	   << ", grade to sign: " << form.getGradeToSign()
	   << ", grade to execute: " << form.getGradeToExecute();
	   return os;
}
