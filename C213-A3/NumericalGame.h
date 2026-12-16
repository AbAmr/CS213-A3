#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <optional>

namespace numericalGame
{
	class NumericalBoard : public bgf::Board<int>
	{
	private:
		static const int blank = 0;
		std::vector<bool> used_nums = std::vector<bool>(10, false);

		bool is_line_15(int a, int b, int c) const;

	public:
		NumericalBoard();
		~NumericalBoard() override = default;

		bool update_board(const bgf::Move<int>& move) override;
		bool is_win(const bgf::Player<int>& player) const override;
		bool is_draw(const bgf::Player<int>& player) const override;
		std::vector<bgf::Move<int>> get_valid_moves(int) const override;
	};

	class numericalUI : public bgf::ConsoleUI<int>
	{
	public:
		std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
		std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
	};

	//free function to play the game
	void play_numerical_game();
}