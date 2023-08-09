#ifndef AGENT_HEADER
#define AGENT_HEADER

#include "mancala.h"

class Agent
{
public:
    virtual int get_move(const Mancala &board) = 0;
};

class Human : public Agent
{
public:
    int get_move(const Mancala &board);
};

class MiniMax : public Agent
{
protected:
    int depth;
    vector<int> weight;
    int player;

    int heuristic_value(Mancala &board);
    int minimax_alpha_beta(Mancala board, int player, int height, int alpha, int beta);

public:
    MiniMax(int player, int depth, int w1, int w2 = 0, int w3 = 0, int w4 = 0);
    int get_move(const Mancala &board);
};

#endif