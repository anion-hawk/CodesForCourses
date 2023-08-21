#include <iostream>
#include "mancala.h"
#include "agent.h"

using namespace std;

void play_game();
int get_input(vector<string> menu);
Agent *choose_player(int player, int n);

const vector<string> main_menu = {"Play new game", "Exit"};
const vector<string> play_menu = {"Human", "Heuristic 1", "Heuristic 2", "Heuristic 3", "Heuristic 4", "Go back"};

Agent *player1, *player2;
Mancala game;
int main()
{
    int n;
    do
    {
        cout << endl
             << endl;
        int n = get_input(main_menu);
        if (n == 2)
            break;

        cout << endl
             << "Choose player 1 (moves first)" << endl;
        n = get_input(play_menu);
        if (n == 6)
            continue;
        player1 = choose_player(1, n);
        cout << endl
             << "Choose player 2" << endl;
        n = get_input(play_menu);
        if (n == 6)
            continue;
        ;
        player2 = choose_player(2, n);
        play_game();
    } while (true);

    cout << endl
         << "Exiting game..." << endl;

    return EXIT_SUCCESS;
}

Agent *choose_player(int player, int n)
{
    if (n == 1)
        return new Human();
    cout << "Enter your preferred depth (10 by default): ";
    int depth;
    cin >> depth;
    if (n == 2)
        return new MiniMax(player, depth, 10);
    if (n == 3)
        return new MiniMax(player, depth, 10, 10);
    if (n == 4)
        return new MiniMax(player, depth, 10, 10, 10);
    if (n == 5)
        return new MiniMax(player, depth, 10, 10, 10, 10);
    return NULL;
}

void play_game()
{
    game = Mancala();
    int player;
    int move;
    int status;
    int wrong_move = 0;
    while (game.is_over() == -1)
    {
        player = game.moves_made() % 2 + 1;
        game.print();

        if (game.is_extra_move())
            cout << "Player " << player << " gets an extra move!" << endl;
        status = -1;
        wrong_move = 0;
        do
        {
            cout << "Move " << game.moves_made() + 1 << ":  " << endl;
            move = player == 1 ? player1->get_move(game) : player2->get_move(game);
            status = game.make_move(move);
            if (status != -1)
                break;
            wrong_move++;
            cout << "Invalid move, try again..." << endl;
        } while (wrong_move < 10);
        cout << "Player " << player << " played bin " << move << endl
             << endl
             << endl;
        if (wrong_move >= 10)
            break;
    };
    cout << endl;
    status = game.is_over();
    game.show_moves = false;
    game.print();
    switch (status)
    {
    case 0:
        cout << "The game is drawn" << endl;
        break;
    case 1:
        cout << "Player 1 won the game" << endl;
        break;
    case 2:
        cout << "Player 2 won the game" << endl;
        break;
    default:
        cout << "Too many invalid moves in this turn, error" << endl;
        break;
    }
    cout << "Score:  " << game.score(1) << " vs. " << game.score(2) << endl;
}

int get_input(vector<string> menu)
{
    int selection = 0;
    do
    {
        for (int i = 0; i < menu.size(); i++)
            cout << i + 1 << ":  " << menu[i] << endl;
        cout << "Select your choice:  ";
        cin >> selection;
        if ((unsigned)(selection - 1) <= (menu.size() - 1))
            return selection;
        cout << "Invalid choice, try again..." << endl
             << endl;
    } while (true);
}
