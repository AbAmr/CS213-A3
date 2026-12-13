#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

namespace DiamondGame
{
    class DiamondBoard : public bgf::Board<char> {
    private:
        static const char blank = ' ';
        static const char blocked = '#';

        bool inside_diamond(int r, int c) const;
        bool check_line(char sym, int len, int skip_dir, int& found_dir) const;

    public:
        DiamondBoard();
        ~DiamondBoard() override = default;

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };

    class DiamondUI : public bgf::ConsoleUI<char> {
    public:
        DiamondUI();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };

    void playDiamondGame();
}