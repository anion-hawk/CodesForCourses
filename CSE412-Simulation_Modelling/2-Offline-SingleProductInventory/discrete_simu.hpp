#ifndef __DISCRETE_EVENT_SIMU_MODEL_HPP__
#define __DISCRETE_EVENT_SIMU_MODEL_HPP__

#include <bits/stdc++.h>
#include <fstream>
#include <iostream>

using namespace std;

class DiscreteEventModel
{
public:
	DiscreteEventModel(int num_events, bool verbose = true, ostream &report_out = cout)
		: report_out(report_out)
	{
		current_time = 0;
		running = false;
		this->verbose = verbose;
		this->num_events = num_events;
		time_next_event.resize(num_events);
		time_last_event = 0;
	}

	virtual ~DiscreteEventModel() {}

	void run()
	{
		running = true;
		init();
		while (running)
		{
			timer_step();
			event_handler();
		}
		if (verbose)
			report();
	}

protected:
	double current_time;
	bool running, verbose;
	ostream &report_out;
	int num_events, next_event;
	vector<double> time_next_event;
	double time_last_event;

	virtual void init() = 0;
	virtual void event_handler() = 0;
	virtual void report() = 0;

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
		if (next_event == -1)
			running = false;
		current_time = min_time_next_event;
	}
};

#endif // __DISCRETE_EVENT_SIMU_MODEL_HPP__