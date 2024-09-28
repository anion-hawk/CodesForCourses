#ifndef __DISCRETE_EVENT_SIMU_MODEL_HPP__
#define __DISCRETE_EVENT_SIMU_MODEL_HPP__

#include <bits/stdc++.h>
#include <fstream>
#include <iostream>

using namespace std;

class DiscreteEventModel
{
public:
	DiscreteEventModel(bool verbose = true)
	{
		current_time = 0;
		running = false;
		this->verbose = verbose;
	}

	virtual ~DiscreteEventModel() {}

	virtual void init() = 0;
	virtual void event_handler() = 0;
	virtual void timer_step() = 0;
	virtual void report() = 0;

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
};

#endif // __DISCRETE_EVENT_SIMU_MODEL_HPP__