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

		std::vector<bgf::Move<int>> get_valid_moves(int) const override {
			std::vector<bgf::Move<int>> valid;
			if (n_moves >= rows * columns) return valid;

			bool odd_turn = (n_moves % 2 == 0);

			for (int num = 1; num <= 9; ++num) {
				bool is_odd = (num % 2 != 0);
				if (is_odd != odd_turn) continue;
				if (used_nums[num]) continue;

				for (int x = 0; x < rows; ++x) {
					for (int y = 0; y < columns; ++y) {
						if (board[x][y] == blank) {
							valid.emplace_back(x, y, num);
						}
					}
				}
			}

			return valid;
		}

		};

		class numericalUI : public bgf::ConsoleUI<int>
		{
			public:

			std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players()override{

				std::string name1 = prompt_player_name("Player 1");
				std::cout << "Choose Player 1 type (1. Human, 2. Random Computer): ";
				int type1;
				std::cin >> type1;
				std::shared_ptr<bgf::Player<int>>player1;

				switch (type1) {

				case 1:
					player1 = std::make_shared<bgf::Player<int>>(name1,1,bgf::PlayerType::HUMAN);
					break;

				case 2:
					player1 = std::make_shared<bgf::RandomPlayer<int>>(name1,1);
					break;

				default:
				while(type1 != 1 && type1 != 2){

					std::cout << "Invalid choice. Choose Player 1 type (1. Human, 2. Random Computer): ";
					std::cin >> type1;

				}	
				if(type1 == 1){
					player1 = std::make_shared<bgf::Player<int>>(name1,1,bgf::PlayerType::HUMAN);
				}
				else{
					player1 = std::make_shared<bgf::RandomPlayer<int>>(name1,1);

				}
				}

				std::string name2 = prompt_player_name("Player 2");
				std::cout << "Choose Player 2 type (1. Human, 2. Random Computer): ";
				int type2;
				std::cin >> type2;
				std::shared_ptr<bgf::Player<int>>player2;

				switch (type2) {
				case 1:
					player2 = std::make_shared<bgf::Player<int>>(name2,2,bgf::PlayerType::HUMAN);
					break;

				case 2:
					player2 = std::make_shared<bgf::RandomPlayer<int>>(name2,2);
					break;

				default:
				while(type2 != 1 && type2 != 2){

					std::cout << "Invalid choice. Choose Player 2 type (1. Human, 2. Random Computer): ";
					std::cin >> type2;

				}	
				if(type2 == 1){
					player2 = std::make_shared<bgf::Player<int>>(name2,2,bgf::PlayerType::HUMAN);
				}
				else{
					player2 = std::make_shared<bgf::RandomPlayer<int>>(name2,2);

				}
				}
				std::array<std::shared_ptr<bgf::Player<int>>, 2> players = { player1, player2 };
				return players;
			}

			std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override{
			std::cout << "Enter your move in the format 'x y symbol' : ";
			int x, y, symbol;
			std::cin >> x >> y >> symbol;
			return std::make_optional(bgf::Move<int>(x, y, symbol));
			}
		};
		
			//free function to play the game
		inline void play_numerical_game(){
			std::shared_ptr<NumericalBoard> board = std::make_shared<NumericalBoard>();
			std::shared_ptr<numericalUI> ui = std::make_shared<numericalUI>();
			std::array<std::shared_ptr<bgf::Player<int>>, 2> players = ui->setup_players();
			bgf::GameEngine<int>game(board, players, ui);
			game.run();
		}
		}