#ifndef MUTANTSTACK_HPP
#define MUTANTSTACK_HPP

#include <stack>

template<class T>
class MutantStack : public std::stack<T> {
	public:
		// ocf
		MutantStack();
		MutantStack(MutantStack const &other);
		MutantStack<T>& operator=(MutantStack<T> const &other);
		~MutantStack();

		// iterator
		typedef	typename std::stack<T>::container_type::iterator iterator;
		iterator begin();
		iterator end();
};

// ocf

template<typename T>
MutantStack<T>::MutantStack() {
}

template<typename T>
MutantStack<T>::MutantStack(MutantStack<T> const& other) : std::stack<T>(other) {
}

template<typename T>
MutantStack<T>& MutantStack<T>::operator=(MutantStack<T> const& other) {
	if (this != &other) {
		std::stack<T>::operator=(other);
	}
	return *this;
}

template<typename T>
MutantStack<T>::~MutantStack() {
}

// iterator

template<typename T>
typename MutantStack<T>::iterator MutantStack<T>::begin() {
	return std::stack<T>::c.begin();
}

template<typename T>
typename MutantStack<T>::iterator MutantStack<T>::end() {
	return std::stack<T>::c.end();
}

#endif
