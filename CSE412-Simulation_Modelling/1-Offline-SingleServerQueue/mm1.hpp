#ifndef __MM1_HPP__
#define __MM1_HPP__

#include "discrete_simu.hpp"

class MM1 : public DiscreteEventModel
{
public:
	MM1(double lambda, double mu, unsigned long long int max_customers, bool verbose = true, ofstream &output = cout) : DiscreteEventModel(verbose, output)
	{
		this->lambda = lambda;
		this->mu = mu;
		this->max_customers = max_customers;
	}

	~MM1() {}

	void init()
	{
		current_time = 0;
		customers_in_queue = 0;
		customers_in_service = 0;
		total_customers = 0;
		total_waiting_time = 0;
		total_service_time = 0;
		total_system_time = 0;
		next_arrival_time = exp_rv(lambda);
		next_departure_time = numeric_limits<double>::infinity();
	}

	void event_handler()
	{
		if (next_arrival_time < next_departure_time)
		{
			current_time = next_arrival_time;
			arrival();
		}
		else
		{
			current_time = next_departure_time;
			departure();
		}
	}

	void timer_step()
	{
		if (customers_in_queue > 0)
			next_departure_time = current_time + exp_rv(mu);
		else
			next_departure_time = numeric_limits<double>::infinity();
	}

	void report()
	{
		output << "Average number of customers in the system: " << total_system_time / current_time << endl;
		output << "Average number of customers in the queue: " << total_waiting_time / current_time << endl;
		output << "Average number of customers in service: " << total_service_time / current_time << endl;
		output << "Average waiting time: " << total_waiting_time / total_customers << endl;
		output << "Average service time: " << total_service_time / total_customers << endl;
		output << "Average system time: " << total_system_time / total_customers << endl;
	}
};

#endif // __MM1_HPP__