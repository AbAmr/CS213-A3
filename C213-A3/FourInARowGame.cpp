#include "FourInARowGame.h"
#include <iostream>
#include <limits>

namespace FourInARowBoardGame {

	//==================== FourInARowBoard ====================

	FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, blank) {}

	bool FourInARowBoard::update_board(const bgf::Move<char>& move)
	{
		int x = move.get_x(), y = move.get_y();
		char s = move.get_symbol();

		if (!in_bounds(x, y) || board[x][y] != blank) return false;

		bool supported = (x == rows - 1) || (board[x + 1][y] != blank);
		if (!supported) return false;

		board[x][y] = s;
		n_moves++;
		return true;
	}

	bool FourInARowBoard::is_win(const bgf::Player<char>& player) const
	{
		char s = player.get_symbol();
		int dx[4] = { 0, 1, 1, 1 };
		int dy[4] = { 1, 0, 1, -1 };

		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < columns; j++)
			{
				if (board[i][j] != s) continue;

				for (int d = 0; d < 4; d++)
				{
					int count = 1;
					int x = i, y = j;

					for (int k = 1; k < 4; k++)
					{
						x += dx[d];
						y += dy[d];
						if (!in_bounds(x, y) || board[x][y] != s) break;
						count++;
					}

					if (count == 4) return true;
				}
			}
		}

		return false;
	}

	bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const
	{
		return (n_moves == rows * columns && !is_win(player));
	}

	std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const
	{
		std::vector<bgf::Move<char>> valid_moves;

		for (int j = 0; j < columns; j++)
		{
			for (int i = rows - 1; i >= 0; i--)
			{
				if (board[i][j] == blank)
				{
					valid_moves.emplace_back(i, j, symbol);
					break;
				}
			}
		}

		return valid_moves;
	}

	//==================== FourInARowUI ====================

	FourInARowUI::FourInARowUI() : bgf::ConsoleUI<char>(3) {}

	std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowUI::setup_players()
	{
		std::string name1 = prompt_player_name("Player 1 (X)");
		std::cout << "Choose Player 1 type (1. Human, 2. Random Computer): ";
		int type1;
		while (!(std::cin >> type1) || (type1 != 1 && type1 != 2))
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid choice. Choose Player 1 type (1. Human, 2. Random Computer): ";
		}

		std::shared_ptr<bgf::Player<char>> player1;
		switch (type1)
		{
		case 1:
			player1 = std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
			break;
		case 2:
			player1 = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');
			break;
		}

		std::string name2 = prompt_player_name("Player 2 (O)");
		std::cout << "Choose Player 2 type (1. Human, 2. Random Computer): ";
		int type2;
		while (!(std::cin >> type2) || (type2 != 1 && type2 != 2))
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid choice. Choose Player 2 type (1. Human, 2. Random Computer): ";
		}

		std::shared_ptr<bgf::Player<char>> player2;
		switch (type2)
		{
		case 1:
			player2 = std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
			break;
		case 2:
			player2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');
			break;
		}

		return { player1, player2 };
	}

	std::optional<bgf::Move<char>> FourInARowUI::get_human_move(const bgf::Player<char>& player)
	{
		int col;
		std::cout << player.get_name() << " (" << player.get_symbol() << "), enter column: ";
		if (!(std::cin >> col))
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			return std::nullopt;
		}

		auto valid_moves = player.get_board_ptr()->get_valid_moves(player.get_symbol());
		for (const auto& m : valid_moves)
		{
			if (m.get_y() == col) return m;
		}

		return std::nullopt;
	}

	//==================== Free variable ====================

	void playFourInARowGame()
	{
		auto board = std::make_shared<FourInARowBoard>();
		auto ui = std::make_shared<FourInARowUI>();
		auto players = ui->setup_players();

		bgf::GameEngine<char> engine(board, players, ui);
		engine.run();
	}

}