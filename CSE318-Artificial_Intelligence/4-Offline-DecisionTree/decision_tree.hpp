#include <bits/stdc++.h>
#include <string>
#include <fstream>
#include <random>

using namespace std;

class DecisionNode
{
private:
    bool leaf;
    int feature;
    DecisionNode *parent;
    int classification;

    void set_parent(DecisionNode *parent) { this->parent = parent; }

public:
    vector<DecisionNode *> children;
    DecisionNode(bool leaf = false);
    void set_feature(int feature, int attribute_count);
    void set_child(int attribute, DecisionNode *child)
    {
        children[attribute] = child;
        child->set_parent(this);
    }
    void set_classification(int classification)
    {
        this->classification = classification;
        leaf = true;
    }
    DecisionNode *get_child(int attribute) { return children[attribute]; }
    int get_feature() { return feature; }
    DecisionNode *get_parent() { return parent; }
    bool is_leaf() { return leaf; }
    int get_classification() { return classification; }
};

class DecisionTreeModel
{
private:
    string data_path;
    ifstream in_file;

    vector<vector<int>> dataset;
    vector<string> feature_list;
    unordered_map<int, vector<string>> attribute_list;
    vector<string> type_list;

    set<int> test, train;
    vector<set<int>> y;
    unordered_map<int, vector<set<int>>> x;

    DecisionNode *root;

    void load_data(char separator);
    void reset();
    int find_attr(int feature, string attribute);
    DecisionNode *decision_learning(set<int> examples, set<int> features, set<int> p_examples);
    DecisionNode *plurality(set<int> examples);
    int common_classification(set<int> examples);
    int select_feature(set<int> features, set<int> examples);
    double entropy(set<int> examples);
    int predict(int data);

    random_device r;
    seed_seq seed{r(), r(), r(), r(), r(), r(), r(), r()};
    mt19937 eng{seed};

public:
    DecisionTreeModel(string data_path, vector<string> features, char separator = ' ');

    void train_test_split(double alpha);
    void train_model();
    double test_model();
};

vector<string>
split(string &str, char sep);