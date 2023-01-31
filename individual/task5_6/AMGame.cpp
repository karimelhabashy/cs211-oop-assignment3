#include "AMGame.h"
#include <bits/stdc++.h>
using namespace std;


Board::Board(int num){
    n = num;
    board.resize(n);
    for ( size_t i = 0; i < n; ++i ) {
        board[i].resize(n);
    }
    for (int i = 1; i < n - 1; i++){
        board[0][i] = 'G';
        board[i][0] = 'R';
    }
}

void Board::display_board() {

    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            cout << "|" << " " << board[i][j] << " |";
        }
        cout << endl;
    }

}

bool Board::is_winner(int player) {

    int count = 0;
    for (int i = 1; i < n - 1; i++){

        if (player == 1) {
            if (board[i][n-1] == 'R') {
                count++;
            }
        }
        else{
            if (board[n-1][i] == 'G') {
                count++;
            }
        }
    }
    if(count == (n-2)){
        return true;
    }
    else{
        return false;
    }
}

bool Board::update_board(int rocket, int player, int mode) {

    int spot;



    if(player == 2){

        for (int i = 0; i < n; i++){
            if(board[i][rocket] == 'G'){
                spot = i;
                break;
            }
        }


        if (board[n-1][rocket] == 'G'){
            if (mode != 1) {
                cout << "This Rocket has already reached its destination\n";
            }
            return false;
        }


        if(board[spot + 1][rocket] == 'R' && board[spot + 2][rocket] == 'R'){
            if (mode != 1) {
                cout << "You cannot move this rocket because the road is already blocked by two Red Rockets\n";
            }
            return false;
        }


        if (board[spot + 1][rocket] == 'R'){
            board[spot + 2][rocket] = 'G';
            board[spot][rocket] = NULL;
            return true;
        }

        if (board[spot + 1][rocket] == NULL ){
            board[spot + 1][rocket] = 'G';
            board[spot][rocket] = NULL;
            return true;
        }


    }

    else {

        for (int i = 0; i < n; i++){
            if(board[rocket][i] == 'R'){
                spot = i;
                break;
            }
        }


        if (board[rocket][n-1] == 'R'){
            if (mode != 1) {
                cout << "This Rocket has already reached its destination\n";
            }
            return false;
        }


        if(board[rocket][spot + 1] == 'G' && board[rocket][spot + 2] == 'G'){
            if (mode != 1) {
                cout << "You cannot move this rocket because the road is already blocked by two Green Rockets\n";
            }
            return false;
        }


        if (board[rocket][spot + 1] == 'G'){
            board[rocket][spot + 2] = 'R';
            board[rocket][spot] = NULL;
            return true;
        }

        if (board[rocket][spot + 1] == NULL ){
            board[rocket][spot + 1] = 'R';
            board[rocket][spot] = NULL;
            return true;
        }
    }


}

bool Board::checkMove(int player) {

    int avail = checkRockets(player);
    if (avail != 1){
        return false;
    }
    int row, col;
    for(int i = 1; i < n - 1; i++){
        for (int j = 1; j < n - 1; j++){
            if (player == 1){
                if(board[i][j] == 'R'){
                    row = i;
                    col = j;
                    break;
                }
            }
            else{
                if(board[i][j] == 'G'){
                    row = i;
                    col = j;
                    break;
                }
            }
        }
    }

    if (player == 1){
        if(board[row][col + 1] == 'R' && board[row][col + 2] == 'R'){
            return true;
        }
    }
    else{
        if(board[row + 1][col] == 'G' && board[row + 2][col] == 'G'){
            return true;
        }
    }
    return false;
}

int Board::checkRockets(int player) {

    int num = 0;
    for (int i = 1; i < n; i++){

        if (player == 1) {
            if (board[n - 1][i] == 'G') {
                num++;
            }
        }
        else{
            if (board[i][n - 1] == 'R') {
               num++;
            }
        }
    }
    return num;
}

int Board::get_n() {
    return n;
}

int Board::checkSpot(int val, int player){

    for (int i = 1; i < n - 1; i++) {

        if (player == 1){

            if(board[val][i] == 'R'){
                return i;
            }

        }
        else if (player == 2){
            if(board[i][val] == 'G'){
                return i;
            }
        }

    }
    return 0;
}

vector<vector<char>> Board::getBoard() {
    return board;
}

vector<int> emptyIndexies(Board brd, int player) {

    vector<int> availMoves;
    int n = brd.get_n();
    for (int i = 1; i < n - 1; i++){
        if (player == 1){
            if(brd.update_board(i, 1, 1)){
                availMoves.push_back(i);
            }
        }
        if (player == 2){
            if(brd.update_board(i, 2, 1)){
                availMoves.push_back(i);
            }
        }

    }
    return availMoves;
}

int evaluateMove(Board brd, int move, int player){
    int result = 0;

    if (player == 1){
        brd.update_board(move, 1, 1);
    }
    else{
        brd.update_board(move, 2, 1);
    }

    int posR = brd.checkSpot(move, 1), posG = brd.checkSpot(move, 2);

    if (player == 1){


        if (brd.getBoard()[move][posR - 1] == 'G'){
            result += 10;
        }

        if (brd.getBoard()[move + 1][posR] == 'R' and brd.checkSpot(posR, 2) < move){
            result += 10;
        }

        if (brd.getBoard()[move - 1][posR] == 'R' and brd.checkSpot(posR, 2) < (move - 1)){
            result += 10;
        }
        if (posR == (brd.get_n() - 1)){
            result += 20;
        }
    }

    if (player == 2){
        if (brd.getBoard()[posG - 1][move] == 'R'){
            result -= 10;
        }
        if (brd.getBoard()[posG][move + 1] == 'G' and brd.checkSpot(posG, 1) < move){
            result -= 10;
        }

        if (brd.getBoard()[posG][move - 1] == 'G' and brd.checkSpot(posG, 1) < (move - 1)){
            result -= 10;
        }
        if (posG == (brd.get_n() - 1)){
            result -= 20;
        }
    }
    return result;

}

Player::Player(char symbol) {
    this -> symbol = symbol;
}

Player::Player(int order, char symbol) {
    this ->symbol = symbol;
}

void Player::get_move(int &x, int n) {

    while (true){
        cout << "Please enter which rocket do you want to move\n>>";
        cin >> x;
        if (x <= (n - 2)){
            break;
        }
        else{
            cout << "Looks like you have entered a wrong number\n";
        }
    }

}

char Player::get_symbol() {
    return symbol;
}

void GameManager::PVP_run() {
    cout << "------Welcome to Rocket Race-----\n";

    string name1, name2;
    cout << "Please enter the first player's name:\n>>";
    getline(cin, name1);
    cout << "Please enter the second player's name:\n>>";
    getline(cin, name2);

    Player player1('R');
    Player player2('G');

    int n, num = 1;
    cout << "So, " << name1 << " and " << name2 << ", enter the size of the board to start the game\n>>";
    cin >> n;

    Board brd(n);

    int rocket;
    bool skip = false;

    while(true){

        if(skip){

            skip = false;
            if (num == 1){
                num = 2;
                cout << "Your turn has been skipped\n";
            }
            else{
                num = 1;
                cout << "Your turn has been skipped\n";
            }
            continue;
        }

        brd.display_board();
        if(num == 1){
            cout << name1 << ", please enter your move:\n";
            while(true){
                player1.get_move(rocket, n);
                if(brd.update_board(rocket, 1, 2)){
                    break;
                }
                cout << "Try again now\n";
            }
            if(brd.is_winner(2)){
                cout << "CONGRATULATIONS!!! " <<  name1 << " has won the game\nHard luck for " << name2 << endl;
                break;
            }
            if(brd.checkMove(1)){
                skip = true;
            }
            num = 2;
        }
        else{
            cout << name2 << ", please enter your move:\n";
            while(true){
                player2.get_move(rocket, n);
                if(brd.update_board(rocket, 2, 2)){
                    break;
                }
                cout << "Try again now\n";
            }
            if(brd.is_winner(1)){
                cout << "CONGRATULATIONS!!! " <<  name2 << " has won the game\nHard luck for " << name1 << endl;
                break;
            }
            if(brd.checkMove(2)){
                skip = true;
            }
            num = 1;
        }
    }




}

ComputerPlayer::ComputerPlayer(char symbol) : Player(symbol){
    this -> symbol = symbol;
}
int ComputerPlayer::minimax(Board brd,int player) {

    vector<int> availMoves = emptyIndexies(brd, player);



    vector<int> movesScores;

    if (brd.is_winner(2)){
        return -10;
    }
    if (brd.is_winner(1)){
        return 10;
    }

    for (int i = 0; i < availMoves.size(); i++){

        int result;

        if (player == 1){
            result = evaluateMove(brd, availMoves[i], 1);
            result += minimax(brd.update_board(availMoves[i], 1, 1), 1);
            movesScores.push_back(result);


        }
        else{
            result = evaluateMove(brd, availMoves[i], 2);
            result += minimax(brd.update_board(availMoves[i], 2, 1), 2);
            movesScores.push_back(result);
        }

    }
    for (int i = 0; i < movesScores.size(); i++){
        cout << movesScores[i] << endl;
    }




    int bestMove;
    if (player == 1){
        int bestScore = -100000000;
        for (int i = 0; i < movesScores.size(); i++){
            if (movesScores[i] > bestScore){
                bestScore = movesScores[i];
                bestMove = availMoves[i];
            }
        }
    }
    if (player == 2){
        int bestScore = 100000000;
        for (int i = 0; i < movesScores.size(); i++){
            if (movesScores[i] < bestScore){
                bestScore = movesScores[i];
                bestMove = availMoves[i];
            }
        }
    }


    return bestMove;


}

void GameManager::PVC_run() {

    string size;
    cout << "Please specify the size of the board\n>>";
    getline(cin, size);
    int sz = stoi(size);
    Board rocketRace(sz);
    string name;
    int x, y;


    cout << "Please enter your name:" << endl << ">>";
    getline(cin, name);

    Player humanPlayer('G');
    ComputerPlayer CPU('R');


    cout << "Game Started\n" << endl;
    int plyr = 1;
    while (true) {



        if(plyr == 1) {
            cout << "Its the Computer turn" << endl;
            vector<int> availMoves = emptyIndexies(rocketRace, 1);
            if(availMoves.size() == 0){
                cout << "The computer has no available moves, its your turn\n";
                plyr = 2;
                continue;
            }
            int bestMove = CPU.minimax(rocketRace, 1);

            rocketRace.update_board(bestMove, 1, 1);
            if (rocketRace.is_winner(1)) {
                rocketRace.display_board();
                cout << "YOU LOST :(, Hard luck" << endl;
                break;
            }
            plyr = 2;
        }
        if (plyr == 2){

            rocketRace.display_board();
            while (true) {


                cout << "Its your turn" << endl;

                humanPlayer.get_move(x, sz);

                if (rocketRace.update_board(x, 2, 2)) {
                    break;
                }
                cout << "Try again now\n";
            }
            if (rocketRace.is_winner(2)) {
                rocketRace.display_board();
                cout << "CONGRATULATIONS!!!! YOU WON THE GAME. HURRAYY!!" << endl;
                break;

            }
            plyr = 1;
        }



}
}