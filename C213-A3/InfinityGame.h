#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::deque<std::pair<int, int>> moves;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
//free function
 inline void play_Infinity_Game(){
			std::shared_ptr<InfinityBoard> board = std::make_shared<InfinityBoard>();
			std::shared_ptr<InfinityConsoleUI> ui = std::make_shared<InfinityConsoleUI>();
			std::array<std::shared_ptr<bgf::Player<char>>, 2> players = ui->setup_players();
			bgf::GameEngine<char>game(board, players, ui);
			game.run();
		}
		