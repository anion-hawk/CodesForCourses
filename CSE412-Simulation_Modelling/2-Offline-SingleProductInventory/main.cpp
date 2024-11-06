#include <iostream>
#include <fstream>
#include "inventory.hpp"

using namespace std;

int main()
{
	ifstream infile("in.txt");
	ofstream outfile("out.txt");

	int init_inventory, months, n_policies, n_demands, small, big;
	double mean_interdemand, setup_cost, incremental_cost, holding_cost, shortage_cost, minlag, maxlag;
	vector<double> cdf_demands;

	double demand;

	infile >> init_inventory >> months >> n_policies;
	infile >> n_demands >> mean_interdemand;
	infile >> setup_cost >> incremental_cost >> holding_cost >> shortage_cost;
	infile >> minlag >> maxlag;
	for (int i = 0; i < n_demands; i++)
	{
		infile >> demand;
		cdf_demands.push_back(demand);
	}

	// Report Writing
	outfile << "------Single-Product Inventory System------" << endl
			<< endl
			<< "Initial inventory level: " << init_inventory << " items" << endl
			<< endl
			<< "Number of demand sizes: " << n_demands << endl
			<< endl
			<< "Distribution function of demand sizes: ";
	for (int i = 0; i < n_demands; i++)
		outfile << std::fixed << std::setprecision(3)
				<< cdf_demands[i] << " ";
	outfile << std::fixed << std::setprecision(2) << endl
			<< endl
			<< "Mean interdemand time: " << mean_interdemand << endl
			<< endl
			<< "Delivery lag range: " << minlag << " to " << maxlag << " months" << endl
			<< endl
			<< "Length of the simulation: " << months << " months" << endl
			<< endl
			<< "Costs:" << endl
			<< "K = " << setup_cost << endl
			<< "i = " << incremental_cost << endl
			<< "h = " << holding_cost << endl
			<< "pi = " << shortage_cost << endl
			<< endl
			<< "Number of policies: " << n_policies << endl
			<< endl;

	outfile << "Policies:" << endl;
	const string separator(100, '-');
	outfile << separator << endl
			<< setw(11) << "Policy"
			<< setw(22) << "Avg_total_cost"
			<< setw(22) << "Avg_ordering_cost"
			<< setw(22) << "Avg_holding_cost"
			<< setw(22) << "Avg_shortage_cost" << endl
			<< separator << endl
			<< endl;

	// Simulation
	SingleProductInventory spi(true, outfile);
	spi.set_initinventory(init_inventory);
	spi.set_months(months);
	spi.set_demand_distribution(cdf_demands);
	spi.set_mean_interdemand_time(mean_interdemand);
	spi.set_costs(setup_cost, incremental_cost, holding_cost, shortage_cost);
	spi.set_delivery_lag(minlag, maxlag);

	for (int i = 0; i < n_policies; i++)
	{
		infile >> small >> big;
		cout << "Policy " << i + 1 << ": " << small << " " << big << endl;
		spi.set_ordering_policy(small, big);
		spi.run();
	}
	outfile << separator << endl;

	infile.close();
	outfile.close();

	return EXIT_SUCCESS;
}