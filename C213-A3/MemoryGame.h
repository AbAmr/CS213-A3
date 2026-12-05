#pragma once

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