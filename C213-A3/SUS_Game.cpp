#include "SUS_Game.h"
#include <iostream>
#include <limits>

namespace SUSBoardGame {

	//==================== SUSBoard ====================

	SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, blank),
		lines({ {
			{ { { 0,0 },{ 0,1 },{ 0,2 } } },
			{ { { 1,0 },{ 1,1 },{ 1,2 } } },
			{ { { 2,0 },{ 2,1 },{ 2,2 } } },
			{ { { 0,0 },{ 1,0 },{ 2,0 } } },
			{ { { 0,1 },{ 1,1 },{ 2,1 } } },
			{ { { 0,2 },{ 1,2 },{ 2,2 } } },
			{ { { 0,0 },{ 1,1 },{ 2,2 } } },
			{ { { 0,2 },{ 1,1 },{ 2,0 } } }
		} }),
		scored{},
		score_S(0),
		score_U(0)
	{
	}

	bool SUSBoard::update_board(const bgf::Move<char>& move)
	{
		int x = move.get_x(), y = move.get_y();
		char s = move.get_symbol();

		if (!in_bounds(x, y) || board[x][y] != blank) return false;
		if (s != 'S' && s != 'U') return false;

		board[x][y] = s;
		n_moves++;

		for (int i = 0; i < 8; i++)
		{
			if (scored[i]) continue;

			char a = board[lines[i][0].first][lines[i][0].second];
			char b = board[lines[i][1].first][lines[i][1].second];
			char c = board[lines[i][2].first][lines[i][2].second];

			if (a == 'S' && b == 'U' && c == 'S')
			{
				scored[i] = true;
				if (s == 'S') score_S++;
				else score_U++;
			}
		}

		return true;
	}

	bool SUSBoard::is_win(const bgf::Player<char>& player) const
	{
		if (n_moves != 9) return false;

		char s = player.get_symbol();
		int my = (s == 'S') ? score_S : score_U;
		int other = (s == 'S') ? score_U : score_S;

		return my > other;
	}

	bool SUSBoard::is_draw(const bgf::Player<char>& player) const
	{
		return (n_moves == 9 && score_S == score_U);
	}

	std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const
	{
		std::vector<bgf::Move<char>> valid_moves;

		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < columns; j++)
			{
				if (board[i][j] == blank)
				{
					valid_moves.emplace_back(i, j, symbol);
				}
			}
		}

		return valid_moves;
	}

	//==================== SUSUI ====================

	SUSUI::SUSUI() : bgf::ConsoleUI<char>(3) {}

	std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSUI::setup_players()
	{
		std::string name1 = prompt_player_name("Player 1 (S)");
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
			player1 = std::make_shared<bgf::Player<char>>(name1, 'S', bgf::PlayerType::HUMAN);
			break;
		case 2:
			player1 = std::make_shared<bgf::RandomPlayer<char>>(name1, 'S');
			break;
		}

		std::string name2 = prompt_player_name("Player 2 (U)");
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
			player2 = std::make_shared<bgf::Player<char>>(name2, 'U', bgf::PlayerType::HUMAN);
			break;
		case 2:
			player2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'U');
			break;
		}

		return { player1, player2 };
	}

	std::optional<bgf::Move<char>> SUSUI::get_human_move(const bgf::Player<char>& player)
	{
		int row, col;
		std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column: ";
		if (!(std::cin >> row >> col))
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			return std::nullopt;
		}
		return bgf::Move<char>(row, col, player.get_symbol());
	}

	//==================== Free variable ====================

	void playSUSGame()
	{
		auto board = std::make_shared<SUSBoard>();
		auto ui = std::make_shared<SUSUI>();
		auto players = ui->setup_players();

		bgf::GameEngine<char> engine(board, players, ui);
		engine.run();
	}

}