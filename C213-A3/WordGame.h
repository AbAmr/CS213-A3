#pragma once

#include "BoardGame_Framework.h"

namespace WordGame{

    class WordBoard : public bgf::Board<char> {
        static const char blank = ' ';
        bool is_valid_word(const std::string& word) const;
        bool has_three_in_a_line() const;

        public:
        WordBoard();

        virtual bool update_board(const bgf::Move<char>& move) override;
        virtual bool is_win(const bgf::Player<char>& player) const override;
        virtual bool is_draw(const bgf::Player<char>& player) const override; 
        virtual std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    };
     class WordUI : public bgf::ConsoleUI<char>
    {
    public:
        WordUI();

        virtual std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        virtual std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };
    class WordRandomPlayer : public bgf::Player<char>
    { 
        std::mt19937 rng{std::random_device{}()};
    public:
        WordRandomPlayer(const std::string& name, char symbol) : bgf::Player<char>(name, symbol,  bgf::PlayerType::RANDOM) {}

      virtual std::optional<bgf::Move<char>> choose_move() override{
      const bgf::Board<char>* board = this->get_board_ptr();
      if(!board) return std::nullopt;
      std::vector<bgf::Move<char>>moves = board->get_valid_moves('A');
      if(moves.empty()) return std::nullopt;
      std::uniform_int_distribution<int> letters('A', 'Z');
      char range = static_cast<char>(letters(rng));
      std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
      std::size_t index = dist(rng);
       return bgf::Move<char>(moves[index].get_x(), moves[index].get_y(), range);
        }

    };

    //free function to play the game
    inline void play_Word_game(){
			std::shared_ptr<WordBoard> board = std::make_shared<WordBoard>();
			std::shared_ptr<WordUI> ui = std::make_shared<WordUI>();
			std::array<std::shared_ptr<bgf::Player<char>>, 2> players = ui->setup_players();
			bgf::GameEngine<char>game(board, players, ui);
			game.run();
		}
}
