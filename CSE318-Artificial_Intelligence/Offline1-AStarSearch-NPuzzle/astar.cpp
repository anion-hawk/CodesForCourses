#include <iostream>
#include "board.hpp"

using namespace std;

void play(Board *curr);
void solve_astar(Board *start_board);

vector<Board *> solution_steps;

Board *start_board;
int main()
{
	int n, temp;
	vector<vector<int>> temp_board;

	// cout << "Enter the size: ";
	cin >> n;

	Board::set_size(n);
	temp_board.resize(n, vector<int>(n));
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			cin >> temp_board[i][j];
	start_board = new Board(temp_board);

	cout << endl
		 << endl;

	if (!start_board->is_solvable())
	{
		cout << "Unsolvable puzzle" << endl;
		return EXIT_SUCCESS;
	}

	Board::heuristic = HAMMING_DISTANCE;
	solve_astar(start_board);

	// cout << "Minimum number of moves = " << solution_steps.size() - 1 << endl;
	// for (int i = 0; i < solution_steps.size(); i++)
	// {
	// 	solution_steps[i]->print();
	// 	cout << endl;
	// }

	Board::heuristic = MANHATTAN_DISTANCE;
	solve_astar(start_board);

	cout << endl
		 << "Minimum number of moves = " << solution_steps.size() - 1 << endl
		 << endl;
	for (int i = 0; i < solution_steps.size(); i++)
	{
		solution_steps[i]->print();
		cout << endl;
	}

	for (int i = 0; i < solution_steps.size(); i++)
	{
		Board *temp = solution_steps[i];
		delete temp;
	}

	return EXIT_SUCCESS;
}

void solve_astar(Board *start_board)
{
	vector<Direction> moves{UP, DOWN, LEFT, RIGHT};

	priority_queue<Board *, vector<Board *>, BoardComparator> min_heap;
	vector<Board *> expanded_boards;
	Board *curr, *temp;

	min_heap.push(start_board);
	while (!min_heap.empty())
	{
		curr = min_heap.top();
		min_heap.pop();
		if (curr->is_solved())
			break;
		expanded_boards.push_back(curr);
		for (int i = 0; i < moves.size(); i++)
		{
			temp = curr->move_blank(moves[i]);
			if (temp != NULL)
				min_heap.push(temp);
		}
	}

	cout << "Explored Nodes using "
		 << (Board::heuristic == HAMMING_DISTANCE ? "Hamming" : "Manhattan")
		 << " distance:  " << min_heap.size() + expanded_boards.size() + 1 << endl
		 << "Expanded Nodes using "
		 << (Board::heuristic == HAMMING_DISTANCE ? "Hamming" : "Manhattan")
		 << " distance:  " << expanded_boards.size() << endl;

	// expanded_boards.push_back(curr);

	solution_steps.resize(0, NULL);
	while (curr != start_board)
	{
		solution_steps.push_back(curr);
		curr = curr->parent();
	}
	solution_steps.push_back(curr);
	reverse(solution_steps.begin(), solution_steps.end());

	while (!min_heap.empty())
	{
		Board *temp = min_heap.top();
		min_heap.pop();
		delete temp;
	}

	// vector<Board *> diff;
	// set_difference(expanded_boards.begin(), expanded_boards.end(),
	// 			   solution_steps.begin(), solution_steps.end(),
	// 			   inserter(diff, diff.begin()));

	// cout << expanded_boards.size() << endl
	// 	 << solution_steps.size() << endl
	// 	 << diff.size() << endl;

	// for (int i = 0; i < diff.size(); i++)
	// {
	// 	Board *temp = diff[i];
	// 	delete temp;
	// }
	expanded_boards.clear();
	// diff.clear();
}

void play(Board *curr)
{

	Board *prev;
	int i = 0;
	while (i != -1)
	{
		prev = curr;
		// min_heap.push(prev);
		// cout << "Hamming: " << curr->hamming_distance() << endl;
		// cout << "Manhattan: " << curr->manhattan_distance() << endl;
		cout << endl;
		cout << "Move " << curr->moves_made() + 1 << ": ";
		cin >> i;
		switch (i)
		{
		case 8:
			curr = curr->move_blank(UP);
			break;

		case 6:
			curr = curr->move_blank(RIGHT);
			break;

		case 2:
			curr = curr->move_blank(DOWN);
			break;

		case 4:
			curr = curr->move_blank(LEFT);
			break;
		}

		if (curr == NULL)
			curr = prev;
		curr->print();
		cout << endl;
	}
}