#ifndef __SINGLE_PRODUCT_INVENTORY_HPP__
#define __SINGLE_PRODUCT_INVENTORY_HPP__

#include "discrete_simu.hpp"
#include "rand_var.hpp"
#include <iostream>

typedef unsigned long long int ull;
typedef long long int ll;

using namespace std;

class SingleProductInventory : public DiscreteEventModel
{
private:
	ll inventory, amount, init_inventory, months, small, big;
	double area_holding, area_shortage, holding_cost, incremental_cost, maxlag, mean_interdemand, minlag, setup_cost, shortage_cost, total_ordering_cost;
	vector<double> cdf_demands;

	void order_arrival()
	{
		inventory += amount;
		time_next_event[0] = numeric_limits<double>::infinity();
	}

	void demand()
	{
		inventory -= (random_integer(cdf_demands) + 1);
		time_next_event[1] = current_time + exp_rv(mean_interdemand);
	}

	void evaluate()
	{
		if (inventory < small)
		{
			amount = big - inventory;
			total_ordering_cost += setup_cost + (incremental_cost * amount);
			time_next_event[0] = current_time + uniform_rv(minlag, maxlag);
		}
		time_next_event[3] = current_time + 1;
	}

	void update_time_stats()
	{
		double time_since_last_event = current_time - time_last_event;
		time_last_event = current_time;
		if (inventory < 0)
			area_shortage -= inventory * time_since_last_event;
		else
			area_holding += inventory * time_since_last_event;
	}

protected:
	void init()
	{
		current_time = 0;

		inventory = init_inventory;
		time_last_event = 0;

		area_holding = 0;
		area_shortage = 0;
		total_ordering_cost = 0;

		time_next_event[0] = numeric_limits<double>::infinity();
		time_next_event[1] = current_time + exp_rv(mean_interdemand);
		time_next_event[2] = months;
		time_next_event[3] = 0;
	}

	void event_handler()
	{
		// cout << "Time: " << current_time << endl
		// 	 << " Event: " << next_event
		// 	 << " Inventory: " << inventory
		// 	 << " Time last: " << time_last_event
		// 	 << "Amount: " << amount << endl;
		update_time_stats();
		// cout << " Area Holding: " << area_holding
		// 	 << " Area Shortage: " << area_shortage
		// 	 << " Total Ordering Cost: " << total_ordering_cost << endl;
		// cout << time_next_event[0] << " " << time_next_event[1] << " " << time_next_event[2] << " " << time_next_event[3] << endl;
		switch (next_event)
		{
		case 0:
			order_arrival();
			break;
		case 1:
			demand();
			break;
		case 3:
			evaluate();
			break;
		case 2:
			running = false;
			break;
		default:
			running = false;
			break;
		}
	}

	void report()
	{
		double avg_holding_cost = holding_cost * area_holding / months;
		double avg_shortage_cost = shortage_cost * area_shortage / months;
		double avg_ordering_cost = total_ordering_cost / months;
		double avg_total_cost = avg_holding_cost + avg_shortage_cost + avg_ordering_cost;
		report_out << std::fixed << std::setprecision(2)
				   << " (" << setw(3) << small << ", " << setw(3) << big << ")"
				   << setw(22) << avg_total_cost
				   << setw(22) << avg_ordering_cost
				   << setw(22) << avg_holding_cost
				   << setw(22) << avg_shortage_cost << endl
				   << endl;
	}

public:
	SingleProductInventory(bool verbose = true, ostream &report_out = cout)
		: DiscreteEventModel(4, verbose, report_out) {}

	~SingleProductInventory() {}

	void set_initinventory(ll init_inventory)
	{
		this->init_inventory = init_inventory;
	}

	void set_months(ull months)
	{
		this->months = months;
	}

	void set_ordering_policy(ll small, ll big)
	{
		this->small = small;
		this->big = big;
	}

	void set_demand_distribution(const vector<double> &cdf_demands)
	{
		this->cdf_demands = cdf_demands;
	}

	void set_mean_interdemand_time(double mean_interdemand)
	{
		this->mean_interdemand = mean_interdemand;
	}

	void set_costs(double setup_cost, double incremental_cost,
				   double holding_cost, double shortage_cost)
	{
		this->setup_cost = setup_cost;
		this->incremental_cost = incremental_cost;
		this->holding_cost = holding_cost;
		this->shortage_cost = shortage_cost;
	}

	void set_delivery_lag(double minlag, double maxlag)
	{
		this->minlag = minlag;
		this->maxlag = maxlag;
	}
};

#endif // __SINGLE_PRODUCT_INVENTORY_HPP__