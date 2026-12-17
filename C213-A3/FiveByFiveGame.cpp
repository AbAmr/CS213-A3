    #include"FiveByFiveGame.h"
    using namespace bgf;
    using namespace FiveByFiveGame;
    using namespace std;
    #include <sstream>

    FiveByFiveBoard::FiveByFiveBoard():Board<char>(5,5,' ') {
        
        }
    bool FiveByFiveBoard::update_board(const bgf :: Move<char>& move){
        int x = move.get_x();
        int y = move.get_y();
        char symbol = move.get_symbol();

    if(!in_bounds(x,y) || board[x][y] != blank){
            return false;
        }
    if(symbol != 'X' && symbol != 'O'){
            return false;
        }    

        board[x][y] = symbol;
        n_moves++;
        return true;
    }    
    
    int FiveByFiveBoard::has_three_in_a_line(char symbol) const {
        int count = 0;

        //check rows
        for(int i=0; i< rows; i++){
            for(int j=0; j<columns-2; j++){
                if(board[i][j] == symbol && board[i][j+1] == symbol && board[i][j+2] == symbol){
                    count++;
                }
            }
        }
        //check columns
        for(int i=0; i< rows-2; i++){
            for(int j=0; j<columns; j++){
                if(board[i][j] == symbol && board[i+1][j] == symbol && board[i+2][j] == symbol){
                    count++;
                }
            }
        }
        //check diagonals
        for(int i=0; i< rows-2; i++){
            for(int j=0; j<columns-2; j++){
                if(board[i][j] == symbol && board[i+1][j+1] == symbol && board[i+2][j+2] == symbol){
                    count++;
                }
            }
        }
        for(int i=0; i< rows-2; i++){
            for(int j=2; j<columns; j++){
                if(board[i][j] == symbol && board[i+1][j-1] == symbol && board[i+2][j-2] == symbol){
                    count++;
                }
            }
        }
        return count;
     }
        bool FiveByFiveBoard::is_win(const bgf :: Player<char>& player)const{
        char symbol = player.get_symbol();
        if(n_moves < 24){
            return false;
        }
        int count = has_three_in_a_line(symbol);
        char opponent_symbol = (symbol == 'X') ? 'O' : 'X';
        int opponent_count = has_three_in_a_line(opponent_symbol);
        if(count > opponent_count){
            return true;
        }
            return false;
        }
        bool FiveByFiveBoard::is_draw(const bgf :: Player<char>& player) const{

            if(n_moves == 24){

        char symbol = player.get_symbol();        
        int count = has_three_in_a_line(symbol);
        char opponent_symbol = (symbol == 'X') ? 'O' : 'X';
        int opponent_count = has_three_in_a_line(opponent_symbol);
        if(count == opponent_count){
            
                return true;
            }
        }
        return false;
        }
        bool FiveByFiveBoard::is_lose(const bgf :: Player<char>& player) const{
            if(n_moves < 24){
            return false;
        }
        char symbol = player.get_symbol();        
        int count = has_three_in_a_line(symbol);
        char opponent_symbol = (symbol == 'X') ? 'O' : 'X';
        int opponent_count = has_three_in_a_line(opponent_symbol);
        if(count < opponent_count){
            
                return true;
            }
        
        return false;   
    }
    vector<Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> valid_moves;
    for(int i=0; i<rows; i++){
        for(int j=0; j<columns; j++){
            if(board[i][j] == blank){
                valid_moves.push_back(Move<char>(i,j,symbol));
            }
        }
    }
    return valid_moves;
 }
 //========================= FiveByFiveUI =============================
FiveByFiveUI::FiveByFiveUI():ConsoleUI<char>(3) {
    }
PlayerType prompt_5x5_player_type(){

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
array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveUI::setup_players(){

    array<std::shared_ptr<Player<char>>, 2> players;
    string name1 = prompt_player_name("Player 1");
    PlayerType type1 = prompt_5x5_player_type();
    if (type1 == PlayerType::HUMAN) {
        players[0] = std::make_shared<Player<char>>(name1, 'X', type1);
    } else if (type1 == PlayerType::RANDOM) {
        players[0] = std::make_shared<RandomPlayer<char>>(name1, 'X');
 }
string name2 = prompt_player_name("Player 2");
    PlayerType type2 = prompt_5x5_player_type();
    cin.ignore(1000, '\n');
    if (type2 == PlayerType::HUMAN) {
        players[1] = std::make_shared<Player<char>>(name2, 'O', type2);
    } else if (type2 == PlayerType::RANDOM) {
        players[1] = std::make_shared<RandomPlayer<char>>(name2, 'O');
 }
    return players;
  }
optional<Move<char>> FiveByFiveUI::get_human_move(const Player<char>& player) {
    int x, y;
    string input;
    stringstream ss;

    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter your move (row and column): ";

    getline(cin, input);
    ss.str(input);

    if (!(ss >> x >> y) || (ss >> input)) {
        cout << "Invalid move. Try again.\n";
        return get_human_move(player);
    }

    return optional<Move<char>>(Move<char>(x, y, player.get_symbol()));
}