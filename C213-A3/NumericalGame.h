#pragma once

#include "BoardGame_Framework.h"
#include <vector>

namespace numericalGame 
{
	class NumericalBoard : public bgf::Board<int>
	{
	private :
		static const int blank = 0;
		std::vector<bool> used_nums = std::vector<bool>(10, false);

		bool is_line_15(int a, int b, int c) const
		{
			return ((a != blank && b != blank && c != blank) && a + b + c == 15);
		}

	public:
		NumericalBoard() : bgf::Board<int>(3, 3, blank) {};
		~NumericalBoard() override = default;

		bool update_board(const bgf::Move<int>& move) override
		{
			int x = move.get_x() , y = move.get_y() , symbol = move.get_symbol();
			if (in_bounds(x, y))
			{
				if (board[x][y] == 0)
				{
					if ((symbol >= 1 && symbol <= 9) && !used_nums[symbol])
					{
						if ((n_moves % 2 == 0 && symbol % 2 == 1) || (n_moves % 2 == 1 && symbol % 2 == 0))
						{
							board[x][y] = symbol;
							used_nums[symbol] = true;
							n_moves++;
							return true;
						}
						
					}
				}
			}

			return false;
		}

		bool is_win(const bgf::Player<int>& player) const override
		{
			for (int i = 0; i <= 2; i++)
			{
				bool row = is_line_15(board[i][0], board[i][1], board[i][2]);
				bool col = is_line_15(board[0][i], board[1][i], board[2][i]);

				if (row || col) return true;
			}

			if (is_line_15(board[0][0], board[1][1], board[2][2])) return true;
			if (is_line_15(board[0][2], board[1][1], board[2][0])) return true;

			return false;
		}

		bool is_draw(const bgf::Player<int>& player) const override
		{
			return (n_moves == 9 && !is_win(player));
		}

	};
}