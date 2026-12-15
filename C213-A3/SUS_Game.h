#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace SUSBoardGame {

	class SUSBoard : public bgf::Board<char>
	{
	private:
		static constexpr char blank = ' ';
		std::array<std::array<std::pair<int, int>, 3>, 8> lines;
		bool scored[8];
		int score_S;
		int score_U;

	public:
		SUSBoard();

		bool update_board(const bgf::Move<char>& move) override;
		bool is_win(const bgf::Player<char>& player) const override;
		bool is_draw(const bgf::Player<char>& player) const override;
		std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	};

	class SUSUI : public bgf::ConsoleUI<char>
	{
	public:
		SUSUI();

		std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
		std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
	};

	void playSUSGame();

}
