#ifndef MANCALA_HEADER
#define MANCALA_HEADER

#include <bits/stdc++.h>
#include <numeric>

using namespace std;

const int BIN_COUNT = 6;

class Mancala
{
private:
    vector<vector<int>> board;
    vector<int> storage, extra_moves, captured_stones;
    int moves;
    bool extra_move;

    void print_labels();
    void print_board();

    void fcout(int n, int width = 2);

public:
    bool show_moves;

    Mancala();
    Mancala(const Mancala &mancala);
    void reset();
    int is_over();
    int moves_made() { return moves; };
    bool is_extra_move() { return extra_move; };
    int make_move(int bin);
    int score(int player);
    void print();

    int sum_bins(int player);
    int extra_moves_earned(int player);
    int stones_captured(int player);
};

#endif