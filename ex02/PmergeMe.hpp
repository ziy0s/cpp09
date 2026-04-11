#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <iostream>
# include <vector>
# include <sys/time.h>
# include <cstdlib>
# include <deque>

std::vector<size_t>	    parceInputV(char *v[]);
std::vector<size_t>		fordJohnsonV(std::vector<size_t> value);

std::deque<size_t>     parceInputD(char *v[]);
std::deque<size_t>     fordJohnsonD(std::deque<size_t> value);



#endif