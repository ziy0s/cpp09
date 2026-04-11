# include "PmergeMe.hpp"

std::vector<size_t>    parceInputV(char *v[])
{
	std::vector<size_t>    res;
	size_t              i = 1;

	while (v[i])
	{
		size_t j = 0;
		while (v[i][j])
		{
			if (!std::isdigit(v[i][j]) && v[i][j] != '+')
				throw ("ERROR: Invalid input !");
			j++;
		}
		size_t  num = std::atoll(v[i]);
		res.push_back(num);
		i++;
	}
	return (res);
}

std::deque<size_t>    parceInputD(char *v[])
{
	std::deque<size_t>    res;
	size_t              i = 1;

	while (v[i])
	{
		size_t j = 0;
		while (v[i][j])
		{
			if (!std::isdigit(v[i][j]) && v[i][j] != '+')
				throw ("ERROR: Invalid input !");
			j++;
		}
		size_t  num = std::atoll(v[i]);
		res.push_back(num);
		i++;
	}
	return (res);
}

std::vector<size_t>	JacobsthalV(const size_t n)
{
	std::vector<size_t>	grop;
	if (n == 0)
		return (grop);
	grop.push_back(1);
	if (n == 1)
		return (grop);

	size_t	a = 1, b = 1, sum = 0, tmp = 0;
	grop.push_back(1);
	while (sum < n)
	{
		tmp = a + 2 * b;
		grop.push_back(tmp);
		sum += tmp;
		a = b;
		b = tmp;
	}
	return (grop);
}

std::deque<size_t>	JacobsthalD(const size_t n)
{
	std::deque<size_t>	grop;
	if (n == 0)
		return (grop);
	grop.push_back(1);
	if (n == 1)
		return (grop);

	size_t	a = 1, b = 1, sum = 0, tmp = 0;
	grop.push_back(1);
	while (sum < n)
	{
		tmp = a + 2 * b;
		grop.push_back(tmp);
		sum += tmp;
		a = b;
		b = tmp;
	}
	return (grop);
}

std::vector<size_t>	fordJohnsonV(std::vector<size_t> value)
{
	if (value.size() <= 1)
		return (value);
	if (value.size() == 2)
	{
		if (value[0] > value[1])
			std::swap(value[0], value[1]);
		return (value);
	}

	std::vector<size_t> wins, los;
	for (size_t i = 0; i < value.size(); ++i)
	{
		if (i + 1 != value.size())
		{
			if (value[i] > value[i + 1])
			{
				wins.push_back(value[i]);
				los.push_back(value[i + 1]);
			}
			else
			{
				wins.push_back(value[i + 1]);
				los.push_back(value[i]);
			}
			i++;
		}
		else
			wins.push_back(value[i]);
	}

	std::vector<size_t> sortedWins = fordJohnsonV(wins);
	std::vector<size_t> groups = JacobsthalV(los.size());

	size_t	ind = 0;
	for (size_t	i = 0; i < groups.size() && ind < los.size(); ++i)
	{
		size_t	size = groups[i];
		size_t	end;
		if (ind + size < los.size())
			end = ind + size;
		else
			end = los.size();

		for (size_t	j = end; j > ind; --j)
		{
			size_t	tmp = los[j - 1];
			std::vector<size_t>::iterator it = std::lower_bound(sortedWins.begin(), sortedWins.end(), tmp);
			sortedWins.insert(it, tmp);
		}
		ind = end;
	}
	return (sortedWins);
}

std::deque<size_t>	fordJohnsonD(std::deque<size_t> value)
{
	if (value.size() <= 1)
		return (value);
	if (value.size() == 2)
	{
		if (value[0] > value[1])
			std::swap(value[0], value[1]);
		return (value);
	}

	std::deque<size_t> wins, los;
	for (size_t i = 0; i < value.size(); ++i)
	{
		if (i + 1 != value.size())
		{
			if (value[i] > value[i + 1])
			{
				wins.push_back(value[i]);
				los.push_back(value[i + 1]);
			}
			else
			{
				wins.push_back(value[i + 1]);
				los.push_back(value[i]);
			}
			i++;
		}
		else
			wins.push_back(value[i]);
	}

	std::deque<size_t> sortedWins = fordJohnsonD(wins);
	std::deque<size_t> groups = JacobsthalD(los.size());

	size_t	ind = 0;
	for (size_t	i = 0; i < groups.size() && ind < los.size(); ++i)
	{
		size_t	size = groups[i];
		size_t	end;
		if (ind + size < los.size())
			end = ind + size;
		else
			end = los.size();

		for (size_t	j = end; j > ind; --j)
		{
			size_t	tmp = los[j - 1];
			std::deque<size_t>::iterator it = std::lower_bound(sortedWins.begin(), sortedWins.end(), tmp);
			sortedWins.insert(it, tmp);
		}
		ind = end;
	}
	return (sortedWins);
}