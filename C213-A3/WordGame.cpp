#include"WordGame.h"
#include<fstream>

using namespace bgf;
using namespace WordGame;
using namespace std;

WordBoard::WordBoard() :Board<char>(3, 3, ' ') {}
bool WordBoard::update_board(const Move<char>& move){
        int x = move.get_x();
        int y = move.get_y();
        char symbol = move.get_symbol();

    if(!in_bounds(x,y) || board[x][y] != blank){
            return false;
        }
    if(symbol <'A'|| symbol >'Z'){
            return false;
        }    

        board[x][y] = symbol;
        n_moves++;
        return true;
    }
bool WordBoard::is_valid_word(const string& word) const{
        // Implementation for checking if a word is valid
       ifstream word_file("dic.txt");
        if(!word_file.is_open()){
            return false;
        }
        string line;
        while(getline(word_file, line)){
            if(line == word){
                return true;
            }
        }
        return false;
    }
bool WordBoard::has_three_in_a_line() const{
        
        //check rows
        for(int i=0; i<rows; i++){
            for(int j=0; j<columns-2; j++){
                string word;
                word+=board[i][j];
                word+=board[i][j+1];
                word+=board[i][j+2];
                if(is_valid_word(word)){
                    return true;
                }
                
            }

        }
        //check columns
        for(int i=0; i<rows-2; i++){
            for(int j=0; j<columns; j++){
                string word;
                word+=board[i][j];
                word+=board[i+1][j];
                word+=board[i+2][j];
                if(is_valid_word(word)){
                    return true;
                }
                
            }

        }
        //check diagonals
        for(int i=0; i<rows-2; i++){
            for(int j=0; j<columns-2; j++){
                string word;
                word+=board[i][j];
                word+=board[i+1][j+1];
                word+=board[i+2][j+2];
                if(is_valid_word(word)){
                    return true;
                }
                
            }

        }
        //check inverse diagonals
        for(int i=0; i<rows-2; i++){
            for(int j=2; j<columns; j++){
                string word;
                word+=board[i][j];
                word+=board[i+1][j-1];
                word+=board[i+2][j-2];
                if(is_valid_word(word)){
                    return true;
                }
            }
        }
        return false;
     }
bool WordBoard::is_win(const Player<char>& player) const{
        return has_three_in_a_line();
     }
bool WordBoard::is_draw(const Player<char>& player) const{
        return n_moves == 9 && !has_three_in_a_line();
     }
vector<Move<char>>WordBoard::get_valid_moves(char symbol) const {
        vector<Move<char>> valid_moves;
        for(int i=0; i<rows;i++){
            for(int j=0; j<columns; j++){
                if(board[i][j] == blank){
                    valid_moves.push_back(Move<char>(i, j, symbol));
                }
            }
        }
        return valid_moves;
     }//========================= WordUI =============================


WordUI::WordUI() :ConsoleUI<char>(3) {}
PlayerType prompt_word_player_type(){

cout << "Choose player type (1. Human, 2. Random Computer): ";
		int type1;
		cin >> type1;

         while (type1 != 1 && type1 != 2 )
       {
        cout<<"invalid choice"<<endl;
        cout<<"Please enter your choice(1 or 2)"<<endl;
        cin>>type1;
       }

        if(type1==1){
           return PlayerType::HUMAN;
        }
        else{
            return PlayerType::RANDOM;
        }
       
       
}    
array<shared_ptr<Player<char>>, 2> WordUI::setup_players(){

    array<shared_ptr<Player<char>>, 2> players;
    string name1 = prompt_player_name("Player 1");
    PlayerType type1 = prompt_word_player_type();

    if (type1 == PlayerType::HUMAN) {
        players[0] = make_shared<Player<char>>(name1, ' ', type1);
    } else if (type1 == PlayerType::RANDOM) {
        players[0] = make_shared<WordRandomPlayer>(name1, ' ');
 }

    string name2 = prompt_player_name("Player 2");
    PlayerType type2 = prompt_word_player_type();

    if (type2 == PlayerType::HUMAN) {
        players[1] = make_shared<Player<char>>(name2, ' ', type2);
    } else if (type2 == PlayerType::RANDOM) {
        players[1] = make_shared<WordRandomPlayer>(name2, ' ');
 }

    return players;
}

optional<Move<char>> WordUI::get_human_move(const Player<char>& player) {
    int x, y;
    char symbol;
    cout <<  player.get_name() << "  " << "enter your move (row and column and symbol): ";
    cin >> x >> y >> symbol;
    if (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid move. Try again.\n";
    return get_human_move(player);
}
    return optional<Move<char>>(Move<char>(x, y, symbol));
}
    
