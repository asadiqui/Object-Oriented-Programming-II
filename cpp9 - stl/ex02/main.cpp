#include "PmergeMe.hpp"
#include <iostream>

int main(int argc, char **argv) {
	if (argc < 2) {
		std::cerr << "Error" << std::endl;
		return 1;
	}
	try {
		PmergeMe p;
		p.parse(argc, argv);
		p.run();
	} catch(const std::exception &){
		std::cerr << "Error" << std::endl;
		return 1;
	}
	return 0;
}
// large test: ./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "`