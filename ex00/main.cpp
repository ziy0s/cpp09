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

	if (year.size() != 4 || (2000 > std::atol(year.c_str())
		|| 2026 < std::atol(year.c_str())))
			return (false);
	
	if (mounth.size() == 0 || mounth.size() > 2 || 1 > std::atoll(mounth.c_str())
		|| 12 < std::atoll(mounth.c_str()))
			return (false);

	if (day.size() == 0 || day.size() > 2 || 1 > std::atoll(day.c_str())
		|| 31 < std::atoll(day.c_str()))
			return (false);

	// if (std::atoll(mounth.c_str()) == 2)
	// {
	// 	if (std::atoll(day.c_str()) > 29)
	// 		return (false);
	// }

	// if (std::atoll(btc.c_str()) < 0
	// 	|| std::atoll(btc.c_str()) > 1000)
	// 		return (false);


	return (true);
}


bool	parceInput(std::string file, const BitcoinExchange& input)
{
	std::ifstream	in(file);
	std::string		line, date, value;
	size_t			pos;

	std::getline(in, line);
	{
		if (line.find("|") == std::string::npos)
			return (false);
		if (line.substr(0, line.find("|") - 1) != "date")
			return (false);
		if (line.substr(line.find("|") + 2) != "value")
			return (false);
	}
	while (std::getline(in, line))
	{
		pos = line.find_last_of("|");
		if (pos == std::string::npos)
		{
			std::cerr << "ERROR: bad input ==> " << line << std::endl;
			continue ;
		}
		date = line.substr(0, pos - 1);
		value = line.substr(pos + 2);

		// std::cout << date << " : " << value << std::endl;
		if (std::atol(value.c_str()) < 0)
		{
			std::cerr << "ERROR: not a positive number." << std::endl;
			continue ;
		}
		if (std::atol(value.c_str()) > 1000)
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
	{
		std::cerr << "ERROR: IIIIIIIII" << std::endl;
		return (1);
	}


}