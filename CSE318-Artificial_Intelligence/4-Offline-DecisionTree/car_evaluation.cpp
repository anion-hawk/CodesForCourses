#include <iostream>
#include <fstream>
#include <bits/stdc++.h>
#include "decision_tree.hpp"

using namespace std;

int main()
{
    int iter_count = 20;
    double total_accuracy = 0, total_accuracy_sqaured = 0;
    string file_path = "car evaluation dataset/car.data";
    vector<string> features = {"buying",
                               "maint",
                               "doors",
                               "persons",
                               "lug_boot",
                               "safety"};
    DecisionTreeModel model(file_path, features, ',');
    cout << endl;
    for (int i = 0; i < iter_count; i++)
    {
        cout << "RUN " << i + 1 << endl;
        model.train_test_split(0.8);
        model.train_model();
        double accuracy = model.test_model();
        cout << "accuracy :  " << accuracy << endl;
        total_accuracy += accuracy;
        total_accuracy_sqaured += accuracy * accuracy;
        cout << endl;
    }
    cout << endl;
    double mean_accuracy = total_accuracy / iter_count;
    cout << "Mean Accuracy:  " << mean_accuracy << endl;
    cout << "Std Dev:  " << sqrt((total_accuracy_sqaured / iter_count) - (mean_accuracy * mean_accuracy)) << endl;
    return EXIT_SUCCESS;
}