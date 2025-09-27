#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <string>
#include <ctime>

class PmergeMe {
private:
	// containers
	std::vector<unsigned int> _v;
	std::deque<unsigned int> _d;

	// private helper methods
	template <typename RandomIt>
	void mergeInsertionSort(RandomIt first, RandomIt last);
	static double nowMicros();
	static void printContainer(const std::vector<unsigned int>& c);
public:
	// ocf
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe &operator=(const PmergeMe &other);
	~PmergeMe();

	// member functions
	void parse(int argc, char **argv);
	void run();

};

#endif