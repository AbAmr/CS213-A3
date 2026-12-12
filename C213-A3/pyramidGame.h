#pragma once

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "BoardGame_Framework.h"

namespace PyramidGame {

    class PyramidBoard : public bgf::Board<char> {
    private:
        static const char blank = ' ';

        bool is_valid_cell(int row, int col) const;
        bool has_three_in_a_line(char symbol) const;

    public:
        PyramidBoard();
        ~PyramidBoard() override = default;

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };

    class PyramidUI : public bgf::ConsoleUI<char> {
    public:
        PyramidUI();
        ~PyramidUI() override = default;

        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };

    void playPyramidGame();

} 