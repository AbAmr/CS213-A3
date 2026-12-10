#pragma once

#include "BoardGame_Framework.h"

namespace FourByFourGame
{
    class FourByFourBoard : public bgf::Board<char> {
    private:
        static const char blank = ' ';

        

    public:
        FourByFourBoard();
        ~FourByFourBoard() override = default;

        bool has_three_in_a_line(char symbol) const;
        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        
    };

    class FourByFourUI : public bgf::ConsoleUI<char> 
    {
    public:
        FourByFourUI();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };

    void play4x4Game();
}