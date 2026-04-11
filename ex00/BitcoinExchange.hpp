#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>
# include <fstream>
# include <string>
# include <cstdlib>
# include <map>


class BitcoinExchange
{
	std::map<std::string, float>    input;
	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange& copy);
		BitcoinExchange&	operator=(const BitcoinExchange& copy);
		~BitcoinExchange();

		BitcoinExchange(std::ifstream &file);

		void	getExchange(std::string date, float value) const;

		// TEST
		// void    check();
};

std::string	removeSpace(std::string date);


#endif