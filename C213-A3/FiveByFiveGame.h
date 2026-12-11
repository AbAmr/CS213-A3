#pragma once

#include "BoardGame_Framework.h"

namespace FiveByFiveGame{

    class FiveByFiveBoard : public bgf::Board<char> {
        int has_three_in_a_line(char symbol) const;
        static const char blank = ' ';

        public:
        FiveByFiveBoard();

        virtual bool update_board(const bgf :: Move<char>& move) override;
        virtual bool is_win(const bgf :: Player<char>& player) const override;
        virtual bool is_draw(const bgf :: Player<char>& player) const override;
        virtual bool is_lose(const bgf :: Player<char>& player) const override;
        virtual std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        
};
    class FiveByFiveUI : public bgf::ConsoleUI<char>
    {
    public:
        FiveByFiveUI();

        virtual std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        virtual std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };

    //free function to play the game
    inline void play_five_by_five_game(){
			std::shared_ptr<FiveByFiveBoard> board = std::make_shared<FiveByFiveBoard>();
			std::shared_ptr<FiveByFiveUI> ui = std::make_shared<FiveByFiveUI>();
			std::array<std::shared_ptr<bgf::Player<char>>, 2> players = ui->setup_players();
			bgf::GameEngine<char>game(board, players, ui);
			game.run();
		}
		
    }
    