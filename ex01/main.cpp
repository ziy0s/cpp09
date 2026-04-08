#include "RPN.hpp"

std::string	parcInput(const char *v)
{
	int	i = 0;
	std::string op = "+-/*";
	while (v[i])
	{
		if (!std::isdigit(v[i]) && op.find(v[i]) == std::string::npos && !std::isspace(v[i]))
			throw ("ERROR: Invalid input!");
		i++;
	}
	return (std::string(v));
}

int	main(int c, char *v[])
{
	if (c != 2)
	{
		std::cerr << "ERROR: ./RPN <Polish_Mathe>" << std::endl;
		return (1);
	}
	try
	{
		std::string input = parcInput(v[1]);
		startRPN(input);
	}
	catch(const char *msg)
	{
		std::cerr << msg << std::endl;
		return (1);
	}
}