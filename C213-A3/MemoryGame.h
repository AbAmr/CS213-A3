#pragma once

#include <array>
#include <iostream>
#include "BoardGame_Framework.h"
#include <memory>
#include <vector>

class MemoryBoard : public bgf::Board<char> {
public:
    MemoryBoard() : bgf::Board<char>(3, 3, ' ') {}

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x();
        int y = move.get_y();
        if (!in_bounds(x, y) || board[x][y] != ' ') return false;
        board[x][y] = move.get_symbol();
        n_moves++;
        return true;
    }

    bool undo_move(const bgf::Move<char>& move) override {
        int x = move.get_x();
        int y = move.get_y();
        if (!in_bounds(x, y) || board[x][y] == ' ') return false;
        board[x][y] = ' ';
        n_moves--;
        return true;
    }

    bool is_win(const bgf::Player<char>& player) const override {
        char s = player.get_symbol();
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
            if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
        }
        if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
        if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
        return false;
    }

    bool is_draw(const bgf::Player<char>& player) const override {
        return n_moves == 9 && !is_win(player);
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        return std::make_unique<MemoryBoard>(*this);
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j] == ' ')
                    moves.emplace_back(i, j, symbol);
        return moves;
    }

    std::vector<std::vector<char>> get_display_matrix() const override {
        std::vector<std::vector<char>> shown = board;
        for (auto& row : shown)
            for (char& c : row)
                if (c != ' ') c = '?';
        return shown;
    }
};
// 
class MemoryUI : public bgf::ConsoleUI<char> {
public:
	MemoryUI() : bgf::ConsoleUI<char>(3) {}

	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
		std::string first_name = prompt_player_name("Player 1");
		std::cout << "Select type for Player 1 (1 = Human, 2 = Random Computer): ";
		int first_type;
		std::cin >> first_type;

		while (first_type != 1 && first_type != 2) {
			std::cout << "Wrong input! Enter 1 for Human or 2 for Random Computer: ";
			std::cin >> first_type;
		}

		std::shared_ptr<bgf::Player<char>> first_player;
		if (first_type == 1) {
			first_player = std::make_shared<bgf::Player<char>>(first_name, 'X', bgf::PlayerType::HUMAN);
		}
		else {
			first_player = std::make_shared<bgf::RandomPlayer<char>>(first_name, 'X');
		}

		std::string second_name = prompt_player_name("Player 2");
		std::cout << "Select type for Player 2 (1 = Human, 2 = Random Computer): ";
		int second_type;
		std::cin >> second_type;

		while (second_type != 1 && second_type != 2) {
			std::cout << "Wrong input! Enter 1 for Human or 2 for Random Computer: ";
			std::cin >> second_type;
		}

		std::shared_ptr<bgf::Player<char>> second_player;
		if (second_type == 1) {
			second_player = std::make_shared<bgf::Player<char>>(second_name, 'O', bgf::PlayerType::HUMAN);
		}
		else {
			second_player = std::make_shared<bgf::RandomPlayer<char>>(second_name, 'O');
		}

		std::array<std::shared_ptr<bgf::Player<char>>, 2> players = { first_player, second_player };
		return players;
	}
	//
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
		std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col: ";
		int row, col;
		std::cin >> row >> col;
		return std::make_optional(bgf::Move<char>(row, col, player.get_symbol()));
	}
};

namespace memoryGame {
	inline void play_memory_game() {
		std::shared_ptr<MemoryBoard> board = std::make_shared<MemoryBoard>();
		std::shared_ptr<MemoryUI> ui = std::make_shared<MemoryUI>();
		std::array<std::shared_ptr<bgf::Player<char>>, 2> players = ui->setup_players();
		bgf::GameEngine<char> engine(board, players, ui);
		engine.run();
	}
}