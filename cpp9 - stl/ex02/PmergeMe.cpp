#include "PmergeMe.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <sys/time.h>

// ocf

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : _v(other._v), _d(other._d) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other) {
	if (this != &other) {
		_v = other._v;
		_d = other._d;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

// member functions

void PmergeMe::parse(int argc, char **argv) {
	_v.clear();
	_d.clear();

	for (int i = 1; i < argc; ++i) {
		std::string s(argv[i]);
		if (s.empty())
			throw std::runtime_error("Error");
		
		for (size_t j = 0; j < s.size(); ++j) {
			if (!std::isdigit(static_cast<unsigned char>(s[j])))
				throw std::runtime_error("Error");
		}

		std::istringstream iss(s);
		long long val;
		iss >> val;
		if (!iss || val < 0 || val > 4294967295LL)
			throw std::runtime_error("Error");

		unsigned int num = static_cast<unsigned int>(val);
		_v.push_back(num);
		_d.push_back(num);
	}
}

void PmergeMe::run() {
	std::vector<unsigned int> v = _v;
	std::deque<unsigned int> d = _d;

	std::cout << "Before\t: ";	printContainer(v);

	double start_time = nowMicros();
	mergeInsertionSort(v.begin(), v.end());
	double end_time = nowMicros();
	double vector_time = end_time - start_time;

	start_time = nowMicros();
	mergeInsertionSort(d.begin(), d.end());
	end_time = nowMicros();
	double deque_time = end_time - start_time;

	std::cout << "After\t: ";		printContainer(v);

	std::cout.setf(std::ios::fixed);
	std::cout.precision(5);
	std::cout << "Time to process a range of " << _v.size() 
		<< " elements with std::vector : " << vector_time << " us" << std::endl;
	std::cout << "Time to process a range of " << _d.size() 
		<< " elements with std::deque  : " << deque_time << " us" << std::endl;
}

// Private helper methods

double PmergeMe::nowMicros() {
	struct timeval tv;
	gettimeofday(&tv, 0);
	return tv.tv_sec * 1e6 + tv.tv_usec;
}

void PmergeMe::printContainer(const std::vector<unsigned int>& c) {
	for (size_t i = 0; i < c.size(); ++i) {
		if (i > 0) std::cout << ' ';
		std::cout << c[i];
	}
	std::cout << std::endl;
}

template <typename RandomIt>
void PmergeMe::mergeInsertionSort(RandomIt first, RandomIt last) {
	typedef typename RandomIt::value_type T;
	size_t n = last - first;

	if (n <= 1) return;

	// simple insertion sort for small arrays
	if (n <= 20) {
		for (RandomIt i = first + 1; i != last; ++i) {
			T key = *i;
			RandomIt j = i;
			while (j != first && *(j - 1) > key) {
				*j = *(j - 1);
				--j;
			}
			*j = key;
		}
		return;
	}

	std::vector<T> larger, smaller;
	larger.reserve((n + 1) / 2);
	smaller.reserve(n / 2);

	// divide pairs
	for (size_t i = 0; i + 1 < n; i += 2) {
		T a = *(first + i);
		T b = *(first + i + 1);
		if (a > b) {
			larger.push_back(a);
			smaller.push_back(b);
		} else {
			larger.push_back(b);
			smaller.push_back(a);
		}
	}

	T oddElement;
	bool hasOdd = (n % 2 == 1);
	if (hasOdd) {
		oddElement = *(first + n - 1);
	}

	// sort larger recursively
	for (size_t i = 0; i < larger.size(); ++i) {
		*(first + i) = larger[i];
	}
	mergeInsertionSort(first, first + larger.size());

	std::vector<T> result;
	result.reserve(n);
	
	for (RandomIt it = first; it != first + larger.size(); ++it) {
		result.push_back(*it);
	}

	// insert smaller elements using binary search
	for (size_t i = 0; i < smaller.size(); ++i) {
		typename std::vector<T>::iterator pos = 
			std::lower_bound(result.begin(), result.end(), smaller[i]);
		result.insert(pos, smaller[i]);
	}

	if (hasOdd) {
		typename std::vector<T>::iterator pos = 
			std::lower_bound(result.begin(), result.end(), oddElement);
		result.insert(pos, oddElement);
	}
	
	// copy result
	for (size_t i = 0; i < result.size(); ++i) {
		*(first + i) = result[i];
	}
}
