#ifndef BITCOIN_EXCHANGE_HPP
#define BITCOIN_EXCHANGE_HPP

#include <string>
#include <map>

class BitcoinExchange {
private:
	// container date,price
	std::map<std::string, double> _rates;
	// parsing
	static bool parseCsvLine(const std::string &line, std::string &date, double &price);
	static bool parseInputLine(const std::string &line, std::string &date, std::string &valueStr);
	static bool isValidDateFormat(const std::string &date);
	static bool isValidDate(const std::string &date);
	static std::string trim(const std::string &s);
	bool findRateOnOrBefore(const std::string &date, double &rate) const;

public:
	// ocf
	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange &other);
	BitcoinExchange &operator=(const BitcoinExchange &other);
	~BitcoinExchange();
	// member functions
	void loadDatabase(const std::string &csvPath);
	void processInputFile(const std::string &inputPath) const;
};

#endif
