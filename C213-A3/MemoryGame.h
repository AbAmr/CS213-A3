#pragma once

#include <array>
#include <iostream>
#include "BoardGame_Framework.h"
#include <memory>
#include <vector>

class MemoryBoard : public bgf::Board<char> {
public:
    MemoryBoard() : bgf::Board<char>(3, 3, ' ') {}

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x();
        int y = move.get_y();
        if (!in_bounds(x, y) || board[x][y] != ' ') return false;
        board[x][y] = move.get_symbol();
        n_moves++;
        return true;
    }

    bool undo_move(const bgf::Move<char>& move) override {
        int x = move.get_x();
        int y = move.get_y();
        if (!in_bounds(x, y) || board[x][y] == ' ') return false;
        board[x][y] = ' ';
        n_moves--;
        return true;
    }

    bool is_win(const bgf::Player<char>& player) const override {
        char s = player.get_symbol();
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
            if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
        }
        if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
        if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
        return false;
    }

    bool is_draw(const bgf::Player<char>& player) const override {
        return n_moves == 9 && !is_win(player);
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        return std::make_unique<MemoryBoard>(*this);
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j] == ' ')
                    moves.emplace_back(i, j, symbol);
        return moves;
    }

    std::vector<std::vector<char>> get_display_matrix() const override {
        std::vector<std::vector<char>> shown = board;
        for (auto& row : shown)
            for (char& c : row)
                if (c != ' ') c = '?';
        return shown;
    }
};
// 
class MemoryUI : public bgf::ConsoleUI<char> {
public:
    MemoryUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

        std::string name1 = prompt_player_name("Player 1");
        bgf::PlayerType type1 = prompt_player_type("Player 1");
        if (type1 == bgf::PlayerType::RANDOM) {
            players[0] = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');
        }
        else {
            players[0] = std::make_shared<bgf::Player<char>>(name1, 'X', type1);
        }

        std::string name2 = prompt_player_name("Player 2");
        bgf::PlayerType type2 = prompt_player_type("Player 2");
        if (type2 == bgf::PlayerType::RANDOM) {
            players[1] = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');
        }
        else {
            players[1] = std::make_shared<bgf::Player<char>>(name2, 'O', type2);
        }

        return players;
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int row, col;
        std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col: ";
        std::cin >> row >> col;
        return bgf::Move<char>(row, col, player.get_symbol());
    }
};

inline void runMemoryGame() {
    auto board = std::make_shared<MemoryBoard>();
    auto ui = std::make_shared<MemoryUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}