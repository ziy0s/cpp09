# include "RPN.hpp"

void	printStack(const std::stack<int> res)
{
	if (res.size() != 1)
		throw ("ERROR: Invalid input");
	std::cout << res.top() << std::endl;
}

void    startRPN(const std::string input)
{
	std::stack<int>    res;
	std::istringstream	iss(input);
	std::string			val;

	while (iss >> val)
	{
		if (val.length() != 1)
			throw ("ERROR: You most split numbers / operations by spaces!");
		if (val.length() == 1 && std::isdigit(val[0]))
		{
			res.push(val[0] - '0');
		}
		else if (val == "+" || val == "-"
			|| val == "/" || val == "*")
		{
			if (res.empty())
				throw ("ERROR: Invalid input");
			int	n1 = res.top();
			res.pop();
			if (res.empty())
				throw ("ERROR: Invalid input");
			int	n2 = res.top();
			res.pop();
			int	sum;
			if (val == "+")
				sum = n2 + n1;
			else if (val == "-")
				sum = n2 - n1;
			else if (val == "/")
			{
				if (n1 == 0)
					throw ("ERROR: You'r try to div on 0!");
				sum = n2 / n1;
			}
			else if (val == "*")
				sum = n2 * n1;
			res.push(sum);
		}
	}
	printStack(res);
}