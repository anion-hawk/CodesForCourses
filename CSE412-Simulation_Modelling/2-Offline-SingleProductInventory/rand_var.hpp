#ifndef __RAND_VAR_HPP__
#define __RAND_VAR_HPP__

#include <cmath> // For log()
#include "lcgrand.h"

double exp_rv(double mean)
{
	double random = lcgrand(1);
	return -mean * log(random);
}

int random_integer(const vector<double> &cdf)
{
	double random = lcgrand(1);
	int i = 0;
	for (i = 0; random > cdf[i]; i++)
		;
	return min(i, (int)cdf.size() - 1);
}

double uniform_rv(double min, double max)
{
	double random = lcgrand(1);
	return min + (max - min) * random;
}

#endif // __RAND_VAR_HPP__