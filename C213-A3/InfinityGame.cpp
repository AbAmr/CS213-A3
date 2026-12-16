#include "InfinityGame.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace bgf;
using namespace std;
using namespace Infinity;

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (n_moves >= 6 && !moves.empty()) {
        auto oldest = moves.front();
        moves.pop_front();
        board[oldest.first][oldest.second] = BLANK;
    }

    board[x][y] = sym;
    moves.push_back({ x, y });
    ++n_moves;

    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves_list;
    moves_list.reserve(9);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves_list.emplace_back(i, j, symbol);
            }
        }
    }

    return moves_list;
}

InfinityConsoleUI::InfinityConsoleUI() : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType InfinityConsoleUI::prompt_infinity_player_type() {
    cout << "Choose player type (1. Human, 2. Random Computer): ";
    int type1;
    cin >> type1;

    while (type1 != 1 && type1 != 2) {
        cout << "Invalid choice" << endl;
        cout << "Please enter your choice(1 or 2)" << endl;
        cin >> type1;
    }

    if (type1 == 1) {
        return PlayerType::HUMAN;
    }
    else {
        return PlayerType::RANDOM;
    }
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;

    string name1 = prompt_player_name("Player 1");
    PlayerType type1 = prompt_infinity_player_type();
    if (type1 == PlayerType::HUMAN) {
        players[0] = std::make_shared<Player<char>>(name1, 'X', type1);
    }
    else if (type1 == PlayerType::RANDOM) {
        players[0] = std::make_shared<RandomPlayer<char>>(name1, 'X');
    }

    string name2 = prompt_player_name("Player 2");
    PlayerType type2 = prompt_infinity_player_type();
    if (type2 == PlayerType::HUMAN) {
        players[1] = std::make_shared<Player<char>>(name2, 'O', type2);
    }
    else if (type2 == PlayerType::RANDOM) {
        players[1] = std::make_shared<RandomPlayer<char>>(name2, 'O');
    }

    return players;
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
    cin >> x >> y;
    return optional<Move<char>>(Move<char>(x, y, player.get_symbol()));
}

void Infinity::play_Infinity_Game()
{
    std::shared_ptr<InfinityBoard> board = std::make_shared<InfinityBoard>();
    std::shared_ptr<InfinityConsoleUI> ui = std::make_shared<InfinityConsoleUI>();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players = ui->setup_players();
    bgf::GameEngine<char>game(board, players, ui);
    game.run();
}