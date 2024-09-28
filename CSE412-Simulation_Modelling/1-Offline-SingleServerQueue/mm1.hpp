#ifndef __MM1_HPP__
#define __MM1_HPP__

typedef unsigned long long int ull;

#include <cmath> // For log()
#include "discrete_simu.hpp"
#include "lcgrand.h"

using namespace std;
class MM1 : public DiscreteEventModel
{
private:
	bool log_verbose;
	ostream &reportfile, &logfile;

	double mean_interarrival, mean_service;
	int next_event, num_events, count_event;
	bool server_busy;
	ull max_customers, num_customers, num_queue, num_delay;
	double area_num_queue, area_server_status, time_last_event, total_delay, time_next_event[2];
	queue<double> arrival_times, departure_times;

	void arrival()
	{
		time_next_event[0] = current_time + exp_rv(mean_interarrival);
		num_customers++;
		if (log_verbose)
			logfile << count_event << ". Next event: Customer " << num_customers << " Arrival" << endl;
		if (server_busy)
		{
			num_queue++;
			arrival_times.push(current_time);
		}
		else
		{
			num_delay++;
			print_delay();
			server_busy = true;
			time_next_event[1] = current_time + exp_rv(mean_service);
		}
	}

	void departure()
	{
		time_next_event[1] = numeric_limits<double>::infinity();
		if (log_verbose)
			logfile << count_event << ". Next event: Customer " << num_customers - arrival_times.size() << " Departure" << endl;
		if (num_queue > 0)
		{
			num_delay++;
			print_delay();
			num_queue--;
			total_delay += current_time - arrival_times.front();
			arrival_times.pop();
			time_next_event[1] = current_time + exp_rv(mean_service);
		}
		else
			server_busy = false;
	}

	void print_delay()
	{
		if (log_verbose)
			logfile << endl
					<< "---------No. of customers delayed: " << num_delay << "--------" << endl
					<< endl;
	}

public:
	MM1(double mean_interarrival, double mean_service, ull max_customers, bool verbose = true, ostream &reportfile = cout, bool log = false, ostream &logfile = cout)
		: DiscreteEventModel(verbose), reportfile(reportfile), logfile(logfile)
	{
		this->mean_interarrival = mean_interarrival;
		this->mean_service = mean_service;
		this->max_customers = max_customers;
		this->log_verbose = log;
	}

	~MM1() {}

	void init()
	{
		num_events = 2;
		current_time = 0;

		server_busy = false;
		num_customers = 0;
		num_queue = 0;
		time_last_event = 0;

		area_num_queue = 0;
		area_server_status = 0;
		total_delay = 0;
		num_delay = 0;
		count_event = 0;

		next_event = 0;
		time_next_event[0] = max_customers > 0 ? current_time + exp_rv(mean_interarrival)
											   : numeric_limits<double>::infinity();
		time_next_event[1] = numeric_limits<double>::infinity();
	}

	void event_handler()
	{
		update_time_stats();
		switch (next_event)
		{
		case 0:
			arrival();
			break;
		case 1:
			departure();
			break;
		default:
			running = false;
			break;
		}
	}

	void timer_step()
	{
		double min_time_next_event = numeric_limits<double>::infinity();
		next_event = -1;
		for (int i = 0; i < num_events; i++)
			if (time_next_event[i] < min_time_next_event)
			{
				min_time_next_event = time_next_event[i];
				next_event = i;
			}
		if (num_customers >= max_customers)
			next_event = -1;
		if (next_event == -1)
			running = false;
		current_time = min_time_next_event;
		count_event++;
	}

	void update_time_stats()
	{
		double time_since_last_event = current_time - time_last_event;
		area_num_queue += num_queue * time_since_last_event;
		area_server_status += server_busy * time_since_last_event;
		time_last_event = current_time;
	}

	void report()
	{
		// std::cout << "\n\nAverage delay in queue"  << (total_of_delays / num_custs_delayed) << " minutes\n\n";

		reportfile << "Single-server Queueing System" << endl;
		reportfile << "Mean interarrival time: "
				   << std::setw(11) << std::fixed << std::setprecision(3)
				   << mean_interarrival << " minutes" << endl;
		reportfile << "Mean service time: "
				   << std::setw(16) << std::fixed << std::setprecision(3)
				   << mean_service << " minutes" << endl;
		reportfile << "Number of customers: "
				   << std::setw(14)
				   << num_customers << endl
				   << endl;

		reportfile << "Average delay in queue: "
				   << std::setw(11) << std::fixed << std::setprecision(3)
				   << total_delay / num_delay << " minutes" << endl;
		reportfile << "Average number in queue: "
				   << std::setw(10) << std::fixed << std::setprecision(3)
				   << area_num_queue / current_time << endl;
		reportfile << "Server utilization: "
				   << std::setw(15) << std::fixed << std::setprecision(3)
				   << area_server_status / current_time << endl;
		reportfile << "Time simulation ended: "
				   << std::setw(12) << std::fixed << std::setprecision(3)
				   << current_time << " minutes" << endl;
	}

	double exp_rv(double mean)
	{
		double random = lcgrand(1);
		return -mean * log(random);
	}
};

#endif // __MM1_HPP__