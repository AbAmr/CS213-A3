#include"InfinityGame.h"

using namespace bgf;
using namespace std;

InfinityConsoleUI::InfinityConsoleUI():ConsoleUI<char>(3) {
    }
PlayerType prompt_Infinity_player_type(){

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
array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players(){

    array<std::shared_ptr<Player<char>>, 2> players;
    string name1 = prompt_player_name("Player 1");
    PlayerType type1 = prompt_Infinity_player_type();
    if (type1 == PlayerType::HUMAN) {
        players[0] = std::make_shared<Player<char>>(name1, 'X', type1);
    } else if (type1 == PlayerType::RANDOM) {
        players[0] = std::make_shared<RandomPlayer<char>>(name1, 'X');
 }
string name2 = prompt_player_name("Player 2");
    PlayerType type2 = prompt_Infinity_player_type();
    if (type2 == PlayerType::HUMAN) {
        players[1] = std::make_shared<Player<char>>(name2, 'O', type2);
    } else if (type2 == PlayerType::RANDOM) {
        players[1] = std::make_shared<RandomPlayer<char>>(name2, 'O');
 }
    return players;
  }       
optional<Move<char>> InfinityConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
    cin >> x >> y;
    return optional<Move<char>>(Move<char>(x, y, player.get_symbol()));
}
