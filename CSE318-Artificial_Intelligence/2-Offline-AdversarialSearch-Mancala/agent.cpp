#include <iostream>
#include "agent.h"

using namespace std;

int Human::get_move(const Mancala &board)
{
    int n;
    cout << "Enter move: ";
    cin >> n;
    return n;
}

MiniMax::MiniMax(int player, int depth, int w1, int w2, int w3, int w4)
{
    this->player = player;
    this->depth = depth;
    weight = {w1, w2, w3, w4};
}

int MiniMax::get_move(const Mancala &board)
{
    int move = 0, best_heuristic = INT_MIN, current_heuristic = INT_MIN;
    for (int i = 1; i <= 6; i++)
    {
        Mancala temp = Mancala(board);
        if (temp.make_move(i) == -1)
            continue;
        if (temp.is_extra_move())
            current_heuristic = minimax_alpha_beta(temp, 0, 1, INT_MIN, INT_MAX);
        else
            current_heuristic = minimax_alpha_beta(temp, 1, 1, INT_MIN, INT_MAX);

        if (current_heuristic > best_heuristic)
        {
            move = i;
            best_heuristic = current_heuristic;
        }
    }

    return move;
}

int MiniMax::minimax_alpha_beta(Mancala board, int turn, int height, int alpha, int beta)
{
    if (height == depth || board.is_over() != -1)
        return heuristic_value(board);

    // turn == 0 ? max : min
    int best_heuristic = turn == 0 ? INT_MIN : INT_MAX;
    int ret_heuristic;
    for (int curr_move = 1; curr_move <= 6; curr_move++)
    {
        Mancala temp = Mancala(board);
        if (temp.make_move(curr_move) == -1)
            continue;

        if (temp.is_extra_move())
            ret_heuristic = minimax_alpha_beta(temp, turn, height + 1, alpha, beta);
        else
            ret_heuristic = minimax_alpha_beta(temp, (1 - turn), height + 1, alpha, beta);

        if (turn == 0)
        {
            best_heuristic = max(best_heuristic, ret_heuristic);
            alpha = max(alpha, ret_heuristic);
        }
        else
        {
            best_heuristic = min(best_heuristic, ret_heuristic);
            beta = min(beta, ret_heuristic);
        }
        if (beta <= alpha)
            break;
    }

    return best_heuristic;
}

int MiniMax::heuristic_value(Mancala &board)
{
    return (weight[0] * (board.score(1) - board.score(2)) +
            weight[1] * (board.sum_bins(0) - board.sum_bins(1))) *
               (player == 1 ? 1 : -1) +
           weight[2] * board.extra_moves_earned(player) +
           weight[3] * board.stones_captured(player);
}