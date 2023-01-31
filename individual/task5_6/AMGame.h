#ifndef INDIVIDUAL_TASK_2_3_AMGAME_H
#define INDIVIDUAL_TASK_2_3_AMGAME_H
#include <bits/stdc++.h>
using namespace std;


class Board {
protected:
    vector<vector<char>> board;
    int n;

public:

    Board(int num);
    void display_board();
    bool is_winner(int player);
    bool update_board (int rocket, int player, int mode);
    bool checkMove(int player);
    int checkRockets(int player);
    int get_n();

    int checkSpot(int val, int player);
    vector<vector<char>> getBoard();

};



///////////////////////////////////////////
// This class represents a player who has
// a name and a symbol to put on board
class Player {
protected:
    char symbol;
public:

    Player (char symbol);
    Player (int order, char symbol);
    virtual void get_move(int& x, int n);
    char get_symbol();
};

class ComputerPlayer : public Player{
public:
    ComputerPlayer(char symbol);
    int minimax(Board brd,int player);
};


///////////////////////////////////////////
class GameManager {
public:
    void PVP_run();
    // This method creates board and players
    // It displays board
    // While True
    //   For each player
    //      It takes a valid move as x, y pair (between 0 - 2)
    //      It updates board and displays it
    //      If winner, declare so and end
    //      If draw, declare so and end
    void PVC_run();

};




#endif //INDIVIDUAL_TASK_2_3_AMGAME_H
