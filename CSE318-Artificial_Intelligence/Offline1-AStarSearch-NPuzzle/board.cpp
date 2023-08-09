#include "board.hpp"

int Board::board_size = 1;

int Board::heuristic = HAMMING_DISTANCE;

Board::Board()
{
        matrix.resize(board_size, vector<int>(board_size));
}

// incomplete - check for size of board
Board::Board(vector<vector<int>> board, Board *p, int m, Direction p_move)
{
        matrix = board;
        parent_board = p;
        moves = m;
        last_move = p_move;

        for (int i = 0; i < board_size; i++)
                for (int j = 0; j < board_size; j++)
                        if (matrix[i][j] == 0)
                                blank_pos = make_pair(i, j);
}

void Board::print()
{
        for (int i = 0; i < board_size; i++)
        {
                for (int j = 0; j < board_size; j++)
                        cout << matrix[i][j] << " ";
                cout << endl;
        }
        // cout << "Move:" << moves << endl;
        // cout << "Hamming: " << hamming_distance() << endl;
        // cout << "Manhattan: " << manhattan_distance() << endl;
        // cout << "PF:" << priority_function() << endl;
}

Board *Board::move_blank(Direction direction)
{
        if (direction.first + last_move.first == 0 &&
            direction.second + last_move.second == 0)
                return NULL;

        pair<int, int> new_blank_pos = make_pair(blank_pos.first + direction.first,
                                                 blank_pos.second + direction.second);

        if ((unsigned)new_blank_pos.first < board_size &&
            (unsigned)new_blank_pos.second < board_size)
        {
                vector<vector<int>> new_board_state = matrix;
                swap(new_board_state[blank_pos.first][blank_pos.second],
                     new_board_state[new_blank_pos.first][new_blank_pos.second]);
                return new Board(new_board_state, this, moves + 1, direction);
        }

        return NULL;
}

// O(n^2) algorithm, used because it runs only once per test case; plan to change to mergesort version
int Board::inversion_count()
{
        int inversion = 0;
        vector<int> tile_sequence;
        tile_sequence.resize(0);
        for (int i = 0; i < board_size; i++)
                tile_sequence.insert(tile_sequence.end(),
                                     matrix[i].begin(), matrix[i].end());

        int zero_position = blank_pos.first * board_size + blank_pos.second;
        tile_sequence.erase(tile_sequence.begin() + zero_position);

        for (int i = 0; i < tile_sequence.size(); i++)
                for (int j = i + 1; j < tile_sequence.size(); j++)
                        if (tile_sequence[i] > tile_sequence[j])
                                inversion++;

        return inversion;
}

bool Board::is_solvable()
{
        if (board_size % 2 == 0)
                return (inversion_count() + board_size - blank_pos.first) % 2 == 1;
        return inversion_count() % 2 == 0;
}

int Board::hamming_distance()
{
        int hamming_dist = 0;
        for (int i = 0; i < board_size; i++)
                for (int j = 0; j < board_size; j++)
                        hamming_dist += (i * board_size + j + 1) != matrix[i][j];
        hamming_dist--; // remove blank
        return hamming_dist;
}

int Board::manhattan_distance()
{
        int manhattan_dist = 0;
        for (int i = 0; i < board_size; i++)
                for (int j = 0; j < board_size; j++)
                {
                        int tile = matrix[i][j] - 1;
                        if (tile != -1)
                                manhattan_dist += abs(i - tile / board_size) + abs(j - tile % board_size);
                }
        return manhattan_dist;
}

int Board::priority_function()
{
        return moves + (1 - heuristic) * hamming_distance() + heuristic * manhattan_distance();
}

bool Board::is_solved()
{
        return hamming_distance() == 0;
}