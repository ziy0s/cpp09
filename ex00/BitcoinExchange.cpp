#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(std::ifstream &file)
{
	std::string	line;

	std::getline(file, line);

	while (std::getline(file, line))
	{
		if (line.find(",") == std::string::npos)
			throw "ERROR : line format error detected !";
		std::string	date = line.substr(0, line.find(","));
		std::string	btc = line.substr(line.find(",") + 1);

		std::map<std::string, float>::iterator it;

		for (it = input.begin(); it != input.end(); ++it)
		{
			if ((*it).first == date)
				throw "ERROR : doublecate date detected !";
		}
		input.insert(std::make_pair(date, std::atof(btc.c_str())));
	}
}



void	BitcoinExchange::check()
{
	std::map<std::string, float>::iterator it;

	for (it = input.begin(); it != input.end(); ++it)
	{
		std::cout << "==> " << (*it).first << " : " << (*it).second << std::endl;
	}
}


BitcoinExchange::~BitcoinExchange() {}


void	BitcoinExchange::getExchange(std::string date, float value) const
{

	std::map<std::string, float>::const_iterator cit = input.upper_bound(date);

	if (cit != input.begin())
	{
		--cit;
		std::cout << date << " => " << value << " = " <<
					// static_cast<float>(value * (*cit).second) << std::endl;
					std::fixed << std::setprecision(4) << value * (*cit).second << std::endl;
	}
	
}


std::string	removeSpace(std::string date)
{
	std::string	res;
	int			check = 1;

	for (size_t i = 0; i != date.size(); ++i)
	{
		if (std::isspace(date[i]) && check)
			continue ;
		else
			res.push_back(date[i]);
	}
	return (res);
}