#include "PmergeMe.hpp"

int main(int c, char *v[])
{
	if (c <= 2)
	{
		std::cerr << "ERROR: ./PmergeMe <N1> <N2> ... <Nn>" << std::endl;
		return (1);
	}
	try
	{
		struct timeval start, end;
		gettimeofday(&start, NULL);
		std::vector<size_t>	res = parceInputV(v);

		std::vector<size_t> sort = fordJohnsonV(res);

		gettimeofday(&end, NULL);
		double vtime = (end.tv_sec - start.tv_sec) +
               (end.tv_usec - start.tv_usec) / 100000.0;

		struct timeval startD, endD;
		gettimeofday(&startD, NULL);

		std::deque<size_t>	resD = parceInputD(v);

		std::deque<size_t>  sortD = fordJohnsonD(resD);

		gettimeofday(&endD, NULL);
		double Dtime = (endD.tv_sec - startD.tv_sec) +
               (endD.tv_usec - startD.tv_usec) / 100000.0;;


		std::cout << "Before\t==> ";
		for (std::vector<size_t>::const_iterator cit = res.begin(); cit != res.end(); ++cit)
		{
			if (cit + 1 != res.end())
				std::cout << *cit << ", ";
			else
				std::cout << *cit << std::endl;
		}

		std::cout << "After\t==> ";
		for (std::vector<size_t>::const_iterator cit = sort.begin(); cit != sort.end(); ++cit)
		{
			if (cit + 1 != sort.end())
				std::cout << *cit << ", ";
			else
				std::cout << *cit << std::endl;
		}
		std::cout << "Time to process a range of " << res.size() << " elements with std::vector => ";
		std::cout << vtime << " us" << std::endl;
		std::cout << "Time to process a range of " << resD.size() << " elements with std::deque => ";
		std::cout << Dtime << " us" << std::endl;
	}
	catch (const char *msg)
	{
		std::cerr << msg << std::endl;
	}
}