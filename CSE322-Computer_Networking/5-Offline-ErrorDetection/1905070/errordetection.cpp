#include <iostream>
#include <string>
#include <random>
#include <stdlib.h>
#include <bits/stdc++.h>

using namespace std;

string color_reset = "\033[0m";
string color_blue = "\033[96m";
string color_red = "\033[91m";
string color_green = "\033[92m";

char pad = '~';

int main()
{
    string message, gen_str;
    int m;
    double p;

    // input
    cout << "enter data string: ";
    getline(cin, message);
    cout << "enter number of data bytes in a row (m): ";
    cin >> m;
    cout << "enter probability (p): ";
    cin >> p;
    cout << "enter generator polynomial: ";
    cin >> gen_str;

    if (p < 0 || p > 1)
    {
        cout << "error in probability value" << endl;
        return EXIT_FAILURE;
    }
    // generator
    bool leading_zero = true;
    vector<bool> generator;
    for (int i = 0; i < gen_str.length(); i++)
    {
        char c = gen_str[i];
        if (c != '1' && c != '0')
            break;
        if (leading_zero && c == '0')
            continue;
        leading_zero = false;
        generator.push_back(c == '0' ? 0 : 1);
    }
    if (generator.size() == 0)
    {
        cout << "error in generator polynomial" << endl;
        return EXIT_FAILURE;
    }

    int m_bit = m * 8;

    cout << endl
         << endl;

    // insert padding
    if (message.length() % m)
        message.insert(message.length(), m - (message.length() % m), pad);

    cout << "data string after padding: " << message << endl;
    cout << endl;

    vector<vector<bool>> data_block;
    for (int i = 0; i < message.length() / m; i++)
    {
        vector<bool> data_row;
        for (int j = 0; j < m; j++)
        {
            char c = message[i * m + j];
            for (int k = 7; k >= 0; c %= 1 << k--)
                data_row.push_back(c >> k);
        }
        data_block.push_back(data_row);
    }

    cout << "data block (ascii code of m characters per row):" << endl;
    for (int i = 0; i < data_block.size(); i++)
    {
        for (int j = 0; j < data_block[i].size(); j++)
            cout << data_block[i][j];
        cout << endl;
    }
    cout << endl;

    // add check bits
    int r = 0;
    while (1 << r < 1 + m_bit + r++)
        ;
    r--;

    for (int i = 0; i < data_block.size(); i++)
    {
        vector<bool>::iterator itr = data_block[i].begin();
        for (int j = 0; j < r; j++)
            data_block[i].insert(itr + (1 << j) - 1, 0);
        for (int j = 0; j < data_block[i].size(); j++)
        {
            // http://www.graphics.stanford.edu/~seander/bithacks.html#DetermineIfPowerOf2
            if (!(j & (j + 1)))
                continue;
            for (int k = 0; k < r; k++)
            {
                int index = 1 << k;
                if ((j + 1) & index)
                    data_block[i][index - 1] = data_block[i][index - 1] ^ data_block[i][j];
            }
        }
    }

    cout << "data block after adding check bits:" << endl;
    for (int i = 0; i < data_block.size(); i++)
    {
        for (int j = 0; j < data_block[i].size(); j++)
        {
            if (!(j & (j + 1)))
                cout << color_green;
            cout << data_block[i][j] << color_reset;
        }
        cout << endl;
    }
    cout << endl;

    // serialize data bits
    vector<bool> data_frame;
    for (int i = 0; i < data_block[0].size(); i++)
    {
        for (int j = 0; j < data_block.size(); j++)
            data_frame.push_back(data_block[j][i]);
    }

    cout << "data bits after column-wise serialization:" << endl;
    for (int i = 0; i < data_frame.size(); i++)
        cout << data_frame[i];
    cout << endl
         << endl;

    // add CRC checksum
    for (int i = 1; i < generator.size(); i++)
        data_frame.push_back(0);

    vector<bool> remainder(data_frame);
    vector<bool>::iterator lead_one = find(remainder.begin(), remainder.end(), 1);
    while (lead_one != remainder.end())
    {
        int start_pos = lead_one - remainder.begin();
        if (start_pos + generator.size() > remainder.size())
            break;
        for (int i = 0; i < generator.size(); i++)
            remainder[start_pos + i] = remainder[start_pos + i] ^ generator[i];
        lead_one = find(remainder.begin(), remainder.end(), 1);
    }

    for (int i = 0; i < remainder.size(); i++)
        data_frame[i] = data_frame[i] ^ remainder[i];

    cout << "data bits after appending CRC checksum (sent frame):" << endl;
    int i;
    for (i = 0; i < data_frame.size() - generator.size() + 1; i++)
        cout << data_frame[i];
    cout << color_blue;
    for (; i < data_frame.size(); i++)
        cout << data_frame[i];
    cout << color_reset;
    cout << endl
         << endl;

    // simulate transmission

    knuth_b rand_engine;
    bernoulli_distribution random_bool(p * 1.5);

    vector<bool> received_frame;
    vector<int> error_index;
    for (int i = 0; i < data_frame.size(); i++)
    {
        bool error = random_bool(rand_engine);
        received_frame.push_back(error ^ data_frame[i]);
        if (error)
            error_index.push_back(i);
    }
    cout << "received frame:" << endl;
    for (int i = 0; i < data_frame.size(); i++)
    {
        if (find(error_index.begin(), error_index.end(), i) != error_index.end())
            cout << color_red;
        cout << received_frame[i] << color_reset;
    }
    cout << endl
         << endl;

    // verify checksum
    vector<bool> check_remainder(received_frame);
    lead_one = find(check_remainder.begin(), check_remainder.end(), 1);
    while (lead_one != check_remainder.end())
    {
        int start_pos = lead_one - check_remainder.begin();
        if (start_pos + generator.size() > check_remainder.size())
            break;
        for (int i = 0; i < generator.size(); i++)
            check_remainder[start_pos + i] = check_remainder[start_pos + i] ^ generator[i];
        lead_one = find(check_remainder.begin(), check_remainder.end(), 1);
    }
    cout << "result of CRC checksum matching: ";
    if (lead_one == check_remainder.end())
        cout << "no ";
    cout << "error detected" << endl
         << endl;

    // reconstruct data block
    received_frame.resize(received_frame.size() - generator.size() + 1);

    int block_size = m_bit + r;
    int block_interval = received_frame.size() / block_size;
    vector<vector<bool>> received_block;
    for (int i = 0; i < block_interval; i++)
    {
        vector<bool> data_row;
        for (int j = 0; j < block_size; j++)
            data_row.push_back(received_frame[i + j * block_interval]);
        received_block.push_back(data_row);
    }

    cout << "data block after removing CRC checksum bits:" << endl;
    for (int i = 0; i < received_block.size(); i++)
    {
        for (int j = 0; j < received_block[i].size(); j++)
        {
            if (find(error_index.begin(), error_index.end(), i + j * block_interval) != error_index.end())
                cout << color_red;
            cout << received_block[i][j] << color_reset;
        }
        cout << endl;
    }
    cout << endl;

    // correct received block
    for (int i = 0; i < received_block.size(); i++)
    {
        for (int j = 0; j < received_block[i].size(); j++)
        {
            if (!(j & (j + 1)))
                continue;
            for (int k = 0; k < r; k++)
            {
                int index = 1 << k;
                if ((j + 1) & index)
                    received_block[i][index - 1] = received_block[i][index - 1] ^ received_block[i][j];
            }
        }
        int index = 0;
        bool error = false;
        for (int j = 0; j < r; j++)
        {
            int k = (1 << j);
            if (received_block[i][k - 1])
            {
                error = true;
                index += k;
            }
        }
        index--;
        if (error && index < block_size)
            received_block[i][index] = !received_block[i][index];
    }

    // remove check bits
    vector<vector<bool>> received_data;
    for (int i = 0; i < received_block.size(); i++)
    {
        vector<bool> data_row;
        for (int j = 0; j < received_block[i].size(); j++)
        {
            if (!(j & (j + 1)))
                continue;
            data_row.push_back(received_block[i][j]);
        }
        received_data.push_back(data_row);
    }

    cout << "data block after removing check bits:" << endl;
    for (int i = 0; i < received_data.size(); i++)
    {
        for (int j = 0; j < received_data[i].size(); j++)
            cout << received_data[i][j];
        cout << endl;
    }
    cout << endl;

    // print message
    string received_message;
    for (int i = 0; i < received_data.size(); i++)
    {
        for (int j = 0; j < m; j++)
        {
            char c = 0;
            for (int k = 0; k < 8; k++)
                c = c | (received_data[i][j * 8 + k] << (7 - k));
            received_message.append(1, c);
        }
    }
    cout << "output frame: " << received_message << endl;

    return EXIT_SUCCESS;
}