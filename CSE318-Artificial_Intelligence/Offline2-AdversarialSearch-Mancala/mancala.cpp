#include "mancala.h"

Mancala::Mancala()
{
    reset();
}

Mancala::Mancala(const Mancala &mancala)
{
    board = mancala.board;
    storage = mancala.storage;
    moves = mancala.moves;
    extra_moves.resize(2, 0);
    captured_stones.resize(2, 0);
    extra_move = mancala.extra_move;
    show_moves = mancala.show_moves;
}

void Mancala::reset()
{
    board.resize(2, vector<int>(BIN_COUNT, 4));
    storage.resize(2, 0);
    extra_moves.resize(2, 0);
    captured_stones.resize(2, 0);
    moves = 0;
    show_moves = true;
    extra_move = false;
}

int Mancala::is_over()
{
    if (sum_bins(0) != 0 && sum_bins(1) != 0)
        return -1;
    if (score(1) > score(2))
        return 1;
    if (score(1) < score(2))
        return 2;
    return 0;
}

int Mancala::score(int player)
{
    if (player < 0 || player > 2)
        return -1;
    return storage[player - 1];
}

int Mancala::make_move(int bin)
{
    if (is_over() != -1)
        return -1;
    if ((unsigned)(bin - 1) > (BIN_COUNT - 1))
        return -1;
    bin--;
    int player = moves % 2;
    int pebbles = board[player][bin];
    if (pebbles == 0)
        return -1;

    extra_move = false;

    board[player][bin] = 0;
    int last_move = 0;
    for (last_move = bin + 1; last_move < BIN_COUNT && pebbles > 0; last_move++)
    {
        board[player][last_move]++;
        pebbles--;
    }
    while (pebbles > 0)
    {
        last_move = 0;

        storage[player]++;
        pebbles--;
        if (pebbles == 0)
        {
            extra_move = true;
            break;
        }

        for (int i = 0; i < BIN_COUNT && pebbles > 0; i++)
        {
            board[1 - player][i]++;
            pebbles--;
        }
        if (pebbles <= 0)
            break;

        for (last_move = 0; last_move < BIN_COUNT && pebbles > 0; last_move++)
        {
            board[player][last_move]++;
            pebbles--;
        }
    }
    last_move--;
    if (last_move >= 0)
        if (board[player][last_move] == 1 && board[1 - player][BIN_COUNT - last_move - 1] != 0)
        {
            captured_stones[player] += board[1 - player][BIN_COUNT - last_move - 1];
            storage[player] += board[1 - player][BIN_COUNT - last_move - 1] + 1;
            board[1 - player][BIN_COUNT - last_move - 1] = 0;
            board[player][last_move] = 0;
        }
    if (is_over() != -1)
    {
        for (int i = 0; i < 2; i++)
            storage[i] += sum_bins(i);
        board.clear();
        board.resize(BIN_COUNT, vector<int>(BIN_COUNT, 0));
    }
    if (extra_move)
        extra_moves[player]++;
    else
        moves++;
    return 0;
}

void Mancala::print()
{
    if (moves % 2 == 0)
    {
        print_board();
        print_labels();
    }
    else
    {
        print_labels();
        print_board();
    }
}

void Mancala::print_labels()
{
    if (!show_moves)
        return;
    cout << "      ";
    if (moves % 2 == 0)
    {
        for (int i = 0; i < BIN_COUNT; i++)
        {
            fcout(i + 1);
            cout << "   ";
        }
    }
    else
    {
        for (int i = BIN_COUNT; i > 0; i--)
        {
            fcout(i);
            cout << "   ";
        }
    }
    cout << endl;
}

void Mancala::print_board()
{
    for (int i = 0; i < 39; i++)
        cout << ".";
    cout << endl;
    cout << "    | ";
    for (int i = BIN_COUNT; i > 0; i--)
    {
        fcout(board[1][i - 1]);
        cout << " | ";
    }
    cout << endl;
    cout << " ";
    fcout(storage[1]);
    cout << " |----|----|----|----|----|----| ";
    fcout(storage[0]);
    cout << endl;
    cout << "    | ";
    for (int i = 0; i < BIN_COUNT; i++)
    {
        fcout(board[0][i]);
        cout << " | ";
    }
    cout << endl;
    for (int i = 0; i < 39; i++)
        cout << ".";
    cout << endl;
}

void Mancala::fcout(int n, int width)
{
    cout.width(width);
    cout << n;
}

int Mancala::sum_bins(int player)
{
    int sum = 0;
    for (int i = 0; i < BIN_COUNT; i++)
        sum += board[player][i];
    return sum;
}

int Mancala::extra_moves_earned(int player)
{
    if ((unsigned)(player - 1) > 1)
        return -1;
    return extra_moves[player - 1];
}

int Mancala::stones_captured(int player)
{
    if ((unsigned)(player - 1) > 1)
        return -1;
    return captured_stones[player - 1];
}
