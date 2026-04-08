#include "BitcoinExchange.hpp"


// bool	parsing(const std::string file)
// {
// 	size_t			pos = file.find_last_of(".");

// 	if (pos == std::string::npos)
// 	{
// 		std::cerr << "ERROR : file most be csv !!!" << std::endl;
// 		return (false);
// 	}
// 	if (file.substr(pos + 1) != "csv")
// 	{
// 		std::cerr << "ERROR : file most be csv !!!" << std::endl;
// 		return (false);
// 	}
// 	return (true);
// }

bool	pars_data(const std::string	line)
{
	int j = 0;
	for (size_t i = 0; i < line.size(); ++i)
	{
		if (line[i] == ',')
			j++;
	}
	if (j != 1)
		return (false);

	if (line.find(",") == std::string::npos)
		return (false);
	if (line.substr(0, line.find(",")) != "date"
		|| line.substr(line.find(",") + 1) != "exchange_rate")
		return (false);
	return (true);
}

bool	pars_line(const std::string line)
{
	size_t	pos = line.find(",");
	if (pos == std::string::npos)
		return (false);

	
	std::string	data = line.substr(0, pos);
	std::string btc = line.substr(pos + 1);

	// std::cout << data << std::endl;
	// std::cout << btc << std::endl;

	int j = 0;

	for (size_t i = 0; i < data.size(); ++i)
	{
		if (data[i] == '-')
			j++;
	}
	if (j != 2)
		return (false);

	std::string year = data.substr(0, data.find_first_of('-'));
	std::string mounth = data.substr(data.find_first_of("-") + 1, data.size() - data.find_last_of("-") - 1);
	std::string day = data.substr(data.find_last_of("-") + 1);

	// std::cout << year << " : " << mounth << " : " << day << std::endl;

	if (year.size() != 4 || (2009 > std::atol(year.c_str())
		|| 2026 < std::atol(year.c_str())))
			return (false);
	
	if (mounth.size() == 0 || mounth.size() > 2 || 1 > std::atoll(mounth.c_str())
		|| 12 < std::atoll(mounth.c_str()))
			return (false);

	if (day.size() == 0 || day.size() > 2 || 1 > std::atoll(day.c_str())
		|| 31 < std::atoll(day.c_str()))
			return (false);

	if (std::atoll(mounth.c_str()) == 2)
	{
		if (std::atoll(day.c_str()) > 29)
			return (false);
	}

	// if (std::atoll(btc.c_str()) < 0
	// 	|| std::atoll(btc.c_str()) > 1000)
	// 		return (false);


	return (true);
}


bool	checkDateValue(std::string &date, std::string &value)
{
	date = removeSpace(date);
	value = removeSpace(value);

	if (std::count(date.begin(), date.end(), '-') != 2)
	{
		std::cerr << "ERROR: something is wrong in date format!" << std::endl;
		return (false);
	}
	if (std::count(value.begin(), value.end(), '.') != 1
		&& std::count(value.begin(), value.end(), '.') != 0)
		{
			std::cerr << "ERROR: something is wrong in value format!" << std::endl;
			return (false);
		}
	
	size_t	pos_f = date.find_first_of("-");
	size_t	pos_e = date.find_last_of("-");
	
	std::string	year = date.substr(0, pos_f);
	std::string	mounth = date.substr(pos_f + 1 , pos_e - pos_f - 1);
	std::string	day = date.substr(pos_e + 1);

	if (year.size() != 4 || (2009 > std::atol(year.c_str())
		|| 2026 < std::atol(year.c_str())))
	{
		std::cerr << "ERROR: something is wrong in year format!" << std::endl;
		return (false);
	}
	if (mounth.size() == 0 || mounth.size() > 2 || 1 > std::atoll(mounth.c_str())
		|| 12 < std::atoll(mounth.c_str()))
	{
		std::cerr << "ERROR: something is wrong in mounth format!" << std::endl;
		return (false);
	}

	if (day.size() == 0 || day.size() > 2 || 1 > std::atoll(day.c_str())
		|| 31 < std::atoll(day.c_str()))
	{
		std::cerr << "ERROR: something is wrong in day format!" << std::endl;
		return (false);
	}

	if (std::atoll(mounth.c_str()) == 2)
	{
		if (std::atoll(day.c_str()) > 29)
		{
			std::cerr << "ERROR: February day contain 1 to 29 as max value!" << std::endl;
			return (false);
		}
	}

	// if (std::atol(year.c_str()) == 2009 && std::atol(mounth.c_str()))

	if (!((std::atol(year.c_str()) % 4 == 0 && std::atol(year.c_str()) % 100 != 0)
		|| (std::atol(year.c_str()) % 400 == 0)))
	{
		if (std::atol(mounth.c_str()) == 2)
		{
			if (std::atoll(day.c_str()) > 28)
			{
				std::cerr << "ERROR: " << year << " is not Leap years!" << std::endl;
				return (false);
			}
		}
	}

	for (size_t i = 0; i < value.size(); ++i)
	{
		if (!std::isdigit(value[i]) && value[i] != '.')
		{
			std::cerr << "ERROR: " << value << " is not valid!" << std::endl;
			return (false);
		}
	}

	return (true);
}

bool	parceInput(std::string file, const BitcoinExchange& input)
{
	std::ifstream	in(file);
	std::string		line, date, value;
	size_t			pos;

	if (!in.is_open())
	{
		std::cerr << "ERROR: can't open input file!" << std::endl;
		return (false);
	}

	std::getline(in, line);
	{
		if (line.find("|") == std::string::npos)
		{
			std::cerr << "ERROR: something is wrong in your input file" << std::endl;
			return (false);
		}
		if (line.substr(0, line.find("|") - 1) != "date")
		{
			std::cerr << "ERROR: something is wrong in your input file" << std::endl;
			return (false);
		}
		if (line.substr(line.find("|") + 2) != "value")
		{
			std::cerr << "ERROR: something is wrong in your input file" << std::endl;
			return (false);
		}
	}
	while (std::getline(in, line))
	{
		if (line.empty())
		{
			std::cerr << "ERROR: empty line !" << line << std::endl;
			continue ;
		}
		pos = line.find_last_of("|");
		if (pos == std::string::npos)
		{
			std::cerr << "ERROR: bad input ==> " << line << std::endl;
			continue ;
		}
		date = line.substr(0, pos - 1);
		value = line.substr(pos + 2);

		if (!checkDateValue(date, value))
			continue ;
		if (std::atol(value.c_str()) < 0)
		{
			std::cerr << "ERROR: not a positive number." << std::endl;
			continue ;
		}
		if (std::atof(value.c_str()) > 1000)
		{
			std::cerr << "ERROR: too large a number." << std::endl;
			continue ;
		}

		input.getExchange(date, std::atof(value.c_str()));
	}
	return (true);
}

int main(int c, char *v[])
{
	if (c != 2)
	{
		std::cerr << "./btc <cvs_file_name>" << std::endl;
		return (1);
	}

	std::string		input(v[1]);
	
	// if (!parsing(input))
	// 	return (1);

	std::ifstream	file("./cpp_09/data.csv");

	if (!file.is_open())
	{
		std::cerr << "ERROR : could not open database file 'data.csv' !!!" << std::endl;
		return (1);
	}

	std::getline(file, input);
	if (!pars_data(input))
	{
		std::cerr << "ERROR : data not correct in file !!!" << std::endl;
		return (1);
	}

	while (std::getline(file, input))
	{
		if (!pars_line(input))
		{
			std::cerr << "ERORR" << std::endl;
			return (1);
		}
	}

	file.clear();
	file.seekg(0, std::ios::beg);

	BitcoinExchange	btc(file);


	// btc.check();

	if (!parceInput(v[1], btc))
		return (1);


}