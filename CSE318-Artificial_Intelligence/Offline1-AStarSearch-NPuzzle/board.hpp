#ifndef BOARD_HEADER
#define BOARD_HEADER

#include <bits/stdc++.h>

#define Direction pair<int, int>

using namespace std;

const Direction UP = make_pair(-1, 0);
const Direction DOWN = make_pair(1, 0);
const Direction LEFT = make_pair(0, -1);
const Direction RIGHT = make_pair(0, 1);

const int HAMMING_DISTANCE = 0;
const int MANHATTAN_DISTANCE = 1;

class Board
{
private:
	static int board_size;
	vector<vector<int>> matrix;
	int moves;
	pair<int, int> blank_pos;
	Board *parent_board;
	Direction last_move;

	int inversion_count();
	int hamming_distance();
	int manhattan_distance();

public:
	static int heuristic;

	Board();
	Board(vector<vector<int>> board, Board *p = NULL, int m = 0, Direction p_move = make_pair(0, 0));

	static int size() { return board_size; };
	static void set_size(int size) { Board::board_size = size; };
	void print();
	int moves_made() { return moves; };
	pair<int, int> blank_position() { return blank_pos; };
	Board *move_blank(Direction direction);
	bool is_solvable();
	bool is_solved();
	int priority_function();
	Board *parent() { return parent_board; };
};

class BoardComparator
{
public:
	bool operator()(Board *lvalue, Board *rvalue)
	{
		return lvalue->priority_function() > rvalue->priority_function();
	}
};

#endif
