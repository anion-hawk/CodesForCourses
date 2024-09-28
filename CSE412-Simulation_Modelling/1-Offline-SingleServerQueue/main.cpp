#include <iostream>
#include <bits/stdc++.h>
#include <fstream>

#include "mm1.hpp"

using namespace std;

int main()
{
	ifstream infile("in.txt");
	ofstream reportfile("out1.txt"), logfile("out2.txt");
	double arrival_rate, service_rate;
	unsigned long long int max_customers;
	infile >> arrival_rate >> service_rate >> max_customers;
	infile.close();

	MM1 mm1(arrival_rate, service_rate, max_customers, true, reportfile, true, logfile);
	mm1.run();

	reportfile.close();
	logfile.close();
	return 0;
}