#include "BitcoinExchange.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cctype>
#include <limits>

// ocf
BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _rates(other._rates) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other) {
	if (this != &other) {
		_rates = other._rates;
	}
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

// parsing

static bool isLeap(int y) {
	return (y%4==0 && y%100!=0) || (y%400==0);
} 

std::string BitcoinExchange::trim(const std::string &s) {
	std::string::size_type start = 0;
	while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])))
		start++;
	std::string::size_type end = s.size();
	while (end > start && std::isspace(static_cast<unsigned char>(s[end-1])))
		end--;
	return s.substr(start, end-start);
}

bool BitcoinExchange::isValidDateFormat(const std::string &date) { // YYYY-MM-DD
	if (date.size() != 10)
		return false;
	for (size_t i = 0; i < date.size(); ++i) {
		if (i == 4 || i == 7) {
			if (date[i] != '-')
				return false;
		}
		else if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return false;
	}
	return true;
}

bool BitcoinExchange::isValidDate(const std::string &date) {
	if (!isValidDateFormat(date)) return false;
	int y = std::atoi(date.substr(0,4).c_str());
	int m = std::atoi(date.substr(5,2).c_str());
	int d = std::atoi(date.substr(8,2).c_str());
	if (m < 1 || m > 12) return false;
	int mdays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
	if (m==2 && isLeap(y)) mdays[1] = 29;
	if (d < 1 || d > mdays[m-1]) return false;
	return true;
}

bool BitcoinExchange::parseCsvLine(const std::string &line, std::string &date, double &price) {
	if (line.empty())
		return false;
	std::string::size_type comma = line.find(',');
	if (comma == std::string::npos)
		return false;
	date = line.substr(0, comma);
	if (!isValidDateFormat(date))
		return false;
	std::string priceStr = trim(line.substr(comma+1));
	std::istringstream iss(priceStr);
	iss >> price;
	if (!iss || !iss.eof())
		return false;
	return true;
}

bool BitcoinExchange::parseInputLine(const std::string &line, std::string &date, std::string &valueStr) {
	std::string::size_type pipe = line.find('|');
	if (pipe == std::string::npos)
		return false;
	date = trim(line.substr(0, pipe));
	valueStr = trim(line.substr(pipe+1));
	if (!isValidDateFormat(date))
		return false;
	return true;
}

bool BitcoinExchange::findRateOnOrBefore(const std::string &date, double &rate) const {
	if (_rates.empty())
		return false;
	std::map<std::string,double>::const_iterator it = _rates.lower_bound(date);
	if (it == _rates.end()) {
		--it;
	} else if (it->first != date) {
		if (it == _rates.begin())
			return false;
		--it;
	}
	rate = it->second;
	return true;
}

// member functions

void BitcoinExchange::loadDatabase(const std::string &csvPath) {
	std::ifstream file(csvPath.c_str());
	if (!file) {
		throw std::runtime_error("Error: could not open file.");
	}
	std::string line;

	// skip header
	if (std::getline(file, line)) {
		if (line.find("date") == std::string::npos || line.find("exchange_rate") == std::string::npos || line.find(',') == std::string::npos) {
			std::string d; double p;
			if (parseCsvLine(line, d, p)) {
				_rates[d] = p;
			}
		}
	}

	// process other lines
	while (std::getline(file, line)) {
		std::string d; double p;
		if (parseCsvLine(line, d, p)) {
			_rates[d] = p;
		}
	}
}

void BitcoinExchange::processInputFile(const std::string &inputPath) const {
	std::ifstream file(inputPath.c_str());
	if (!file) {
		std::cerr << "Error: could not open file." << std::endl;
		return;
	}
	std::string line;

	// skip header
	if (std::getline(file, line)) {
		bool isHeader = (line.find("date") != std::string::npos && 
		                 line.find("value") != std::string::npos && 
		                 line.find('|') != std::string::npos);
		if (!isHeader) {
			file.seekg(0);
		}
	}

	// process other lines
	while (std::getline(file, line)) {
		if (line.empty())
			continue;
		std::string date, valueStr;
		if (!parseInputLine(line, date, valueStr)) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}
		if (!isValidDate(date)) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}
		double value;
		std::istringstream iss(valueStr);
		iss >> value;
		if (!iss || !iss.eof()) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}
		if (value < 0) {
			std::cerr << "Error: not a positive number." << std::endl;
			continue;
		}
		if (value > 1000) {
			std::cerr << "Error: too large a number." << std::endl;
			continue;
		}
		double rate;
		if (!findRateOnOrBefore(date, rate)) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}
		double result = rate * value;
		std::cout << date << " => " << value << " = " << result << std::endl;
	}
}
