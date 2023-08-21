#include <iostream>
#include <fstream>
#include <bits/stdc++.h>
#include <random>

using namespace std;

// create source of randomness, and initialize it with non-deterministic seed
random_device r;
seed_seq seed{r(), r(), r(), r(), r(), r(), r(), r()};
mt19937 eng{seed};

// filestreams
ifstream graph_file;
ofstream result_file;

// iteration control
const int MAX_ITERATION = 500;

// graph structure
int v, e;
vector<unordered_map<int, int>> adj_list;

// max cut structure
int iter_count, maxcut_cost;
int min_edge, max_edge;
unordered_set<int> u;
vector<unordered_set<int>> x, subsets;

void insert(int vertex, int bucket)
{
    if ((unsigned)bucket > 1)
        return;
    x[bucket].insert(vertex);
    u.erase(vertex);
}

bool find(int vertex, int bucket)
{
    if ((unsigned)bucket > 1)
        return false;
    return x[bucket].find(vertex) != x[bucket].end();
}

// calculates the sum of weights that are incident on vertex with endpoints in the opposite subset
int sigma(int vertex, int bucket)
{
    if ((unsigned)bucket > 1)
        return -1;
    int sum = 0;
    unordered_map<int, int>::iterator itr;
    for (itr = adj_list[vertex].begin(); itr != adj_list[vertex].end(); itr++)
    {
        if (find(itr->first, 1 - bucket))
            sum += itr->second;
    }
    return sum;
}

// calculates the change in objective function
int delta(int vertex, int bucket)
{
    if ((unsigned)bucket > 1)
        return -1;
    return (sigma(vertex, 1 - bucket) - sigma(vertex, bucket));
}

int maxcut()
{
    int cut = 0;
    unordered_set<int>::iterator itr;
    for (itr = x[0].begin(); itr != x[0].end(); itr++)
    {
        cut += sigma(*itr, 0);
    }

    return cut;
}

void set_maxcut()
{
    subsets = x;
    maxcut_cost = maxcut();
}

void reset()
{
    iter_count = 0;
    maxcut_cost = 0;
    u.clear();
    x.clear();
    subsets.clear();
    for (int i = 0; i < 2; i++)
    {
        unordered_set<int> temp;
        x.push_back(temp);
    }
    for (int i = 0; i < v; u.insert(i++))
        ;
}

void init()
{
    v = 0;
    e = 0;
    adj_list.clear();
    min_edge = INT_MAX;
    max_edge = INT_MIN;
    // initialize values
    graph_file >> v >> e;
    for (int i = 0; i < v; i++)
    {
        unordered_map<int, int> temp;
        adj_list.push_back(temp);
    }

    int a, b, w;
    // renames vertices starting from 0 instead of 1
    for (int i = 0; i < e; i++)
    {
        graph_file >> a >> b >> w;
        adj_list[--a][--b] = w;
        adj_list[b][a] = w;
        if (w < min_edge)
            min_edge = w;
        if (w > max_edge)
            max_edge = w;
    }

    reset();
}

int random_maxcut(bool LOCAL_SEARCH = false)
{
    // a distribution that takes randomness and produces values in specified range
    uniform_int_distribution<> dist(0, 1);
    for (int i = 0; i < v; i++)
        insert(i, dist(eng));
    if (!LOCAL_SEARCH)
        set_maxcut();
    return EXIT_SUCCESS;
}

int semi_greedy_maxcut(double alpha, bool GRASP = false)
{
    int min_weight, max_weight;
    double cutoff = min_edge + alpha * (max_edge - min_edge);
    vector<pair<int, int>> rcl_e;
    for (int i = 0; i < v; i++)
    {
        unordered_map<int, int>::iterator itr;
        for (itr = adj_list[i].begin(); itr != adj_list[i].end(); itr++)
            if (i < itr->first && itr->second >= cutoff)
                rcl_e.push_back(make_pair(i, itr->first));
    }
    uniform_int_distribution<> dist(0, rcl_e.size() - 1);
    pair<int, int> edge = rcl_e[dist(eng)];
    insert(edge.first, 0);
    insert(edge.second, 1);
    vector<vector<int>> sigma_vals;
    while (u.size() != 0)
    {
        min_weight = INT_MAX;
        max_weight = INT_MIN;
        sigma_vals.clear();
        sigma_vals.resize(2, vector<int>(v, 0));
        vector<int> rcl;

        unordered_set<int>::iterator itr;
        for (itr = u.begin(); itr != u.end(); itr++)
        {
            sigma_vals[0][*itr] = sigma(*itr, 0);
            sigma_vals[1][*itr] = sigma(*itr, 1);
            min_weight = min(min(sigma_vals[0][*itr], sigma_vals[1][*itr]), min_weight);
            max_weight = max(max(sigma_vals[0][*itr], sigma_vals[1][*itr]), max_weight);
        }

        cutoff = min_weight + alpha * (max_weight - min_weight);
        for (itr = u.begin(); itr != u.end(); itr++)
        {
            if (max(sigma_vals[0][*itr], sigma_vals[1][*itr]) >= cutoff)
                rcl.push_back(*itr);
        }
        uniform_int_distribution<> dist(0, rcl.size() - 1);
        int i = dist(eng);
        if (sigma_vals[0][rcl[i]] > sigma_vals[1][rcl[i]])
            insert(rcl[i], 0);
        else
            insert(rcl[i], 1);
    }
    if (!GRASP)
        set_maxcut();
    return EXIT_SUCCESS;
}

int local_search_maxcut(bool GRASP = false)
{
    if (!GRASP)
    {
        random_maxcut(true);
        iter_count = 0;
    }
    bool change = true;
    while (change)
    {
        change = false;
        for (int i = 0; i < v && !change; i++)
        {
            if (find(i, 0) && delta(i, 0) > 0) // condition to remove from x[0]
            {
                x[0].erase(i);
                x[1].insert(i);
                change = true;
            }
            else if (find(i, 1) && delta(i, 1) > 0) // condition to remove from x[1]
            {
                x[1].erase(i);
                x[0].insert(i);
                change = true;
            }
        }
        if (!GRASP)
            iter_count++;
    }
    if (!GRASP)
        set_maxcut();
    return EXIT_SUCCESS;
}

int grasp_maxcut()
{
    iter_count = 0;
    for (int i = 0; i < MAX_ITERATION; i++)
    {
        semi_greedy_maxcut(0.8, true);
        local_search_maxcut(true);
        if (maxcut() > maxcut_cost)
        {
            set_maxcut();
            iter_count = i;
        }
    }
    return EXIT_SUCCESS;
}

void gen_report(int id)
{
    cout << "Test case " << id << " started." << endl;

    init();
    result_file << "G" << to_string(id) << "," << v << "," << e << ",";
    int avg_maxcut, avg_iteration;

    // random
    avg_maxcut = avg_iteration = 0;
    for (int i = 0; i < MAX_ITERATION; i++)
    {
        reset();
        random_maxcut();
        avg_maxcut += maxcut_cost;
    }
    avg_maxcut /= MAX_ITERATION;
    result_file << avg_maxcut << ",";
    cout << "\t\t random" << endl;

    // greedy
    reset();
    semi_greedy_maxcut(1.0);
    result_file << maxcut_cost << ",";
    cout << "\t\t greedy" << endl;

    // semi-greedy
    avg_maxcut = avg_iteration = 0;
    for (int i = 0; i < MAX_ITERATION; i++)
    {
        reset();
        semi_greedy_maxcut(0.8);
        avg_maxcut += maxcut_cost;
    }
    avg_maxcut /= MAX_ITERATION;
    result_file << avg_maxcut << ",";
    cout << "\t\t semi greedy" << endl;

    // local search
    reset();
    local_search_maxcut();
    result_file << iter_count << "," << maxcut_cost << ",";
    cout << "\t\t local search" << endl;

    // GRASP
    reset();
    grasp_maxcut();
    result_file << iter_count << "," << maxcut_cost;
    cout << "\t\t grasp" << endl;

    result_file << endl;
    cout << "Test case " << id << " completed." << endl;
}

int main()
{
    int file_count = 54;
    result_file.open("summary" + to_string(MAX_ITERATION) + ".csv");
    result_file << "Name,|V|,|E|,Random,Greedy,SemiGreedy(alpha=0.8),LocalSearch Iterations, LocalSearch Value, GRASP iterations, GRASP value" << endl;
    for (int i = 1; i <= file_count; i++)
    {
        string filename = "set1/g" + to_string(i) + ".rud";
        graph_file.open(filename);
        gen_report(i);
        graph_file.close();
    }
    result_file.close();
    return EXIT_SUCCESS;
}