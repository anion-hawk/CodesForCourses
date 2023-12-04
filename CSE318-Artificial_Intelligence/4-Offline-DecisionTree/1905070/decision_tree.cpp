#include "decision_tree.hpp"

void find_segfault()
{
    cout << "im here" << endl;
}

DecisionTreeModel::DecisionTreeModel(string data_path, vector<string> features, char separator)
{
    reset();
    this->data_path = data_path;
    in_file.open(data_path);
    vector<string>::iterator itr;
    for (int i = 0; i < features.size(); i++)
    {
        feature_list.push_back(features[i]);
        vector<string> temp_list;
        attribute_list[i] = temp_list;
        vector<set<int>> temp_x;
        x[i] = temp_x;
    }
    load_data(separator);
    in_file.close();
}

void DecisionTreeModel::load_data(char separator)
{
    string record;
    int row_count = 0;
    while (in_file >> record)
    {
        vector<string> attributes = split(record, separator);
        if (attributes.size() > feature_list.size() + 1)
        {
            cout << "Dataset has mismatch at row "
                 << row_count + 1 << endl;
            return;
        }
        int i;
        vector<int> data;
        for (i = 0; i < attributes.size() - 1; i++)
        {
            int n = find_attr(i, attributes[i]);
            data.push_back(n);
            x[i][n].insert(row_count);
        }
        dataset.push_back(data);
        int n = find_attr(i, attributes[i]);
        y[n].insert(row_count);
        row_count++;
    }
    cout << "dataset has been loaded : " << dataset.size() << " rows" << endl;
}

void DecisionTreeModel::train_test_split(double alpha)
{
    train.clear();
    test.clear();
    for (int i = 0; i < dataset.size(); i++)
        train.insert(i);
    // a distribution that takes randomness and produces values in specified range
    std::uniform_int_distribution<> dist(0, dataset.size());
    while (train.size() > alpha * dataset.size())
    {
        int row = dist(eng) % dataset.size();
        train.erase(row);
        test.insert(row);
    }
    cout << "dataset has been split : " << train.size() << "/" << test.size() << endl;
}

void DecisionTreeModel::train_model()
{
    int node_count = 1;

    set<int> features;
    for (int i = 0; i < feature_list.size(); i++)
        features.insert(i);
    root = decision_learning(train, features, train);
    cout << "model trained successfully" << endl;
}

DecisionNode *DecisionTreeModel::decision_learning(set<int> examples, set<int> features, set<int> p_examples)
{
    if (examples.size() == 0)
        return plurality(p_examples);
    int classification = common_classification(examples);
    if (classification != -1)
    {
        DecisionNode *node = new DecisionNode(true);
        node->set_classification(classification);
        return node;
    }
    if (features.size() == 0)
        return plurality(examples);
    DecisionNode *node = new DecisionNode();
    int feature = select_feature(features, examples);
    // if (feature == -1)
    // {
    //     cout << "$$ decision learning: " << feature << endl;
    //     for (auto itr = features.begin(); itr != features.end(); itr++)
    //         cout << *itr << " ";
    //     cout << endl;
    // }
    node->set_feature(feature, attribute_list[feature].size());
    features.erase(feature);
    for (int i = 0; i < attribute_list[feature].size(); i++)
    {
        set<int> feature_examples;
        set_intersection(examples.begin(), examples.end(),
                         x[feature][i].begin(), x[feature][i].end(),
                         inserter(feature_examples, feature_examples.begin()));
        DecisionNode *child = decision_learning(feature_examples, features, examples);
        node->set_child(i, child);
    }
    return node;
}

double DecisionTreeModel::test_model()
{
    set<int>::iterator itr;
    double accuracy = 0;
    for (itr = test.begin(); itr != test.end(); itr++)
    {
        int pred = predict(*itr);
        // cout << *itr << ":  " << pred << endl;
        if (find(y[pred].begin(), y[pred].end(), *itr) != y[pred].end())
            accuracy++;
    }
    cout << "correct predictions :  " << accuracy << '/' << test.size() << endl;
    return accuracy / test.size();
}

int DecisionTreeModel::predict(int data)
{
    DecisionNode *node = root;
    while (!node->is_leaf())
    {

        int attr = dataset[data][node->get_feature()];
        // cout << "node: " << node->is_leaf() << " " << node->get_classification() << " " << node->get_feature() << " " << attr << " " << node->children.size() << endl;
        // cout << (node->get_child(attr) == NULL) << endl;
        node = node->get_child(attr);
    }
    // cout << "leaf: " << node->is_leaf() << " " << node->get_classification() << " " << node->get_feature() << endl;

    return node->get_classification();
}

int DecisionTreeModel::select_feature(set<int> features, set<int> examples)
{
    int feature = -1;
    double min_entropy = entropy(examples);
    // cout << "initial min entropy: " << min_entropy << endl;
    set<int>::iterator itr;
    for (itr = features.begin(); itr != features.end(); itr++)
    {
        double feature_entropy = 0;
        int f = *itr;
        for (int i = 0; i < attribute_list[f].size(); i++)
        {
            set<int> intersect;
            set_intersection(examples.begin(), examples.end(),
                             x[f][i].begin(), x[f][i].end(),
                             inserter(intersect, intersect.begin()));
            feature_entropy += intersect.size() * entropy(intersect) / examples.size();
        }
        // cout << "feature:" << f << "  entropy:" << feature_entropy << endl;
        if (feature_entropy <= min_entropy || feature == -1)
        {

            min_entropy = feature_entropy;
            feature = f;
            // cout << "update " << min_entropy << " " << feature << endl;
        }
    }
    return feature;
}

double DecisionTreeModel::entropy(set<int> examples)
{
    double entropy = 0;
    for (int i = 0; i < type_list.size(); i++)
    {
        set<int> intersect;
        set_intersection(examples.begin(), examples.end(),
                         y[i].begin(), y[i].end(),
                         inserter(intersect, intersect.begin()));
        if (intersect.size() > 0)
            entropy += intersect.size() * (log(examples.size() / intersect.size())) / examples.size();
    }
    return entropy;
}

int DecisionTreeModel::common_classification(set<int> examples)
{
    int classification = -1;
    set<int> intersect;
    for (int i = 0; i < type_list.size(); i++)
    {
        set<int> intersect;
        set_intersection(examples.begin(), examples.end(),
                         y[i].begin(), y[i].end(),
                         inserter(intersect, intersect.begin()));
        if (intersect.size() == examples.size())
            classification = i;
    }
    return classification;
}

DecisionNode *DecisionTreeModel::plurality(set<int> examples)
{
    DecisionNode *node = new DecisionNode(true);
    int max_count = -1;
    int classification = -1;
    for (int i = 0; i < type_list.size(); i++)
    {
        set<int> intersect;
        set_intersection(examples.begin(), examples.end(),
                         y[i].begin(), y[i].end(),
                         inserter(intersect, intersect.begin()));
        int count = intersect.size();
        if (count > max_count)
        {
            max_count = count;
            classification = i;
        }
    }
    node->set_classification(classification);
    return node;
}

int DecisionTreeModel::find_attr(int feature, string attribute)
{
    vector<string> &list = feature == feature_list.size() ? type_list
                                                          : attribute_list[feature];
    vector<string>::iterator pos = find(list.begin(), list.end(), attribute);
    if (pos == list.end())
    {
        list.push_back(attribute);
        pos = find(list.begin(), list.end(), attribute);
        set<int> temp;
        if (feature < feature_list.size())
            x[feature].push_back(temp);
        else
            y.push_back(temp);
    }
    return pos - list.begin();
}

void DecisionTreeModel::reset()
{
    data_path = "";

    dataset.clear();
    feature_list.clear();
    attribute_list.clear();
    type_list.clear();
    test.clear();
    train.clear();
    y.clear();
    x.clear();
}

DecisionNode::DecisionNode(bool leaf)
{
    this->leaf = leaf;
    feature = -1;
    classification = -1;
    parent = NULL;
    children.clear();
}

void DecisionNode::set_feature(int feature, int attribute_count)
{
    this->feature = feature;
    children.resize(attribute_count);
}

vector<string> split(string &str, char sep)
{
    vector<string> tokens;
    string::iterator itr;
    for (itr = str.begin(); itr != str.end(); itr++)
    {
        int begin = itr - str.begin();
        // cout << begin << ":";
        while (*itr != sep && itr != str.end())
            itr++;
        int end = itr - str.begin();
        // cout << end << ":" << str.substr(begin, end - begin) << endl;
        tokens.push_back(str.substr(begin, end - begin));
        if (itr == str.end())
            break;
    }
    return tokens;
}