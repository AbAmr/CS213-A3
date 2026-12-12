#include "pyramidGame.h"
#include <iostream>

namespace PyramidGame {

//==================== PyramidBoard ====================

	PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, blank) {}

	bool PyramidBoard::is_valid_cell(int row, int col) const 
	{
		if (row == 0)
		{
			if (col == 2) return true;
		}
		else if (row == 1)
		{
			if (col >= 1 && col <= 3) return true;
		}
		else if (row == 2)
		{
			if (col >= 0 && col <= 4) return true;
		}
		
		return false;
	}

	bool PyramidBoard::has_three_in_a_line(char symbol) const 
	{
		int colSum = 0;

		for (int i = 0; i <= 2;i++) //check Column
		{
			if (board[i][2] == symbol) colSum++;
			else colSum = 0;
			 
			if (colSum == 3) return true;
		}

		int rowSum = 0;

		for (int i = 1; i <= 2; i++) //check Rows
		{
			rowSum = 0;
			for (int j = 0; j <= 4; j++)
			{
				if (is_valid_cell(i, j))
				{
					if (board[i][j] == symbol) rowSum++;
					else rowSum = 0;

					if (rowSum == 3) return true;
				}
			}
		}

		int firstDiag = 0;
		int secondDiag = 0;

		for (int i = 0; i <= 2; i++) //check Diagonals
		{
			if (board[i][2 - i] == symbol) firstDiag++;
			else firstDiag = 0;

			if (board[i][2 + i] == symbol) secondDiag++;
			else secondDiag = 0;

			if (firstDiag == 3 || secondDiag == 3) return true;
		}

		return false;
	}

	bool PyramidBoard::update_board(const bgf::Move<char>& move) 
	{
		int x = move.get_x(), y = move.get_y();

		if (is_valid_cell(x, y))
		{
			if (board[x][y] == blank)
			{
				board[x][y] = move.get_symbol();
				n_moves++;
				return true;
			}
		}

		return false;
	}

	bool PyramidBoard::is_win(const bgf::Player<char>& player) const 
	{
		return has_three_in_a_line(player.get_symbol());
	}

	bool PyramidBoard::is_draw(const bgf::Player<char>& player) const 
	{
		return (n_moves == 9 && !is_win(player));
	}

	std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const 
	{
		std::vector<bgf::Move<char>> valid_moves;

		for (int i = 0; i <= 2; i++) 
		{
			for (int j = 0; j <= 4; j++) 
			{
				if (is_valid_cell(i, j) && board[i][j] == blank) 
				{
					valid_moves.emplace_back(i, j, symbol);
				}
			}
		}

		return valid_moves;
	}

//==================== PyramidUI ====================

	PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {}

	void PyramidUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
		if (matrix.empty() || matrix[0].empty()) return;

		const int step = cell_width + 1; 

		std::cout << "\n    ";
		for (int j = 0; j < 5; ++j) {
			std::cout << std::setw(step) << j;
		}
		std::cout << "\n";

		std::cout << "     " << std::string(8, ' ') << std::string(step + 1, '-') << "\n";
		std::cout << std::setw(2) << 0 << "   " << std::string(8, ' ')
			<< "|" << std::setw(cell_width) << matrix[0][2] << "|\n";

		std::cout << "     " << std::string(4, ' ') << std::string(step * 3 + 1, '-') << "\n";
		std::cout << std::setw(2) << 1 << "   " << std::string(4, ' ') << "|";
		for (int j = 1; j <= 3; ++j) {
			std::cout << std::setw(cell_width) << matrix[1][j] << "|";
		}
		std::cout << "\n";

		std::cout << "     " << std::string(step * 5 + 1, '-') << "\n";
		std::cout << std::setw(2) << 2 << "   |";
		for (int j = 0; j <= 4; ++j) {
			std::cout << std::setw(cell_width) << matrix[2][j] << "|";
		}
		std::cout << "\n";
		std::cout << "     " << std::string(step * 5 + 1, '-') << "\n\n";
	}

	std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() 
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

	std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) 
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

	void playPyramidGame() 
	{
		auto board = std::make_shared<PyramidBoard>();
		auto ui = std::make_shared<PyramidUI>();
		auto players = ui->setup_players();

		bgf::GameEngine<char> engine(board, players, ui);
		engine.run();
	}

} 