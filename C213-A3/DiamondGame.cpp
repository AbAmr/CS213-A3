
#include "DiamondGame.h"
#include <cmath>
#include <iostream>
#include <limits>

namespace DiamondGame {

    bool DiamondBoard::inside_diamond(int r, int c) const
    {
        if (!in_bounds(r, c))
            return false;

        int row_diff = abs(r - 2);
        int col_diff = abs(c - 2);

        return row_diff + col_diff <= 2;
    }

    bool DiamondBoard::check_line(char sym, int len, int skip_dir, int& found_dir) const
    {
        int dr[4] = { 0, 1, 1, 1 };
        int dc[4] = { 1, 0, 1, -1 };

        for (int dir = 0; dir < 4; dir++)
        {
            if (dir == skip_dir)
                continue;

            for (int r = 0; r < 5; r++)
            {
                for (int c = 0; c < 5; c++)
                {
                    if (!inside_diamond(r, c))
                        continue;

                    int count = 0;
                    int row = r;
                    int col = c;

                    while (inside_diamond(row, col) && board[row][col] == sym)
                    {
                        count++;
                        row += dr[dir];
                        col += dc[dir];
                    }

                    if (count >= len)
                    {
                        found_dir = dir;
                        return true;
                    }
                }
            }
        }

        return false;
    }

    DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, blank)
    {
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                if (!inside_diamond(r, c))
                    board[r][c] = blocked;
            }
        }
    }

    bool DiamondBoard::update_board(const bgf::Move<char>& move)
    {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!inside_diamond(x, y))
            return false;

        if (board[x][y] != blank)
            return false;

        board[x][y] = sym;
        n_moves++;

        return true;
    }

    bool DiamondBoard::is_win(const bgf::Player<char>& player) const
    {
        char sym = player.get_symbol();

        int dir3 = -1;
        int dir4 = -1;

        bool has_three = check_line(sym, 3, -1, dir3);
        bool has_four = check_line(sym, 4, dir3, dir4);

        if (has_three && has_four)
            return true;

        has_four = check_line(sym, 4, -1, dir4);
        has_three = check_line(sym, 3, dir4, dir3);

        return has_four && has_three;
    }

    bool DiamondBoard::is_draw(const bgf::Player<char>& player) const
    {
        if (is_win(player))
            return false;

        return n_moves >= 13;
    }

    std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
    {
        std::vector<bgf::Move<char>> valid;

        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                if (inside_diamond(r, c) && board[r][c] == blank)
                {
                    valid.emplace_back(r, c, symbol);
                }
            }
        }

        return valid;
    }

    DiamondUI::DiamondUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players()
    {
        std::string name1 = prompt_player_name("Player 1 (X)");

        int type1;
        std::cout << "Choose Player 1 type (1. Human, 2. Random Computer): ";
        std::cin >> type1;

        while (type1 != 1 && type1 != 2)
        {
            std::cout << "Invalid choice. Enter 1 or 2: ";
            std::cin >> type1;
        }

        std::shared_ptr<bgf::Player<char>> player1;

        if (type1 == 1)
            player1 = std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
        else
            player1 = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');


        std::string name2 = prompt_player_name("Player 2 (O)");

        int type2;
        std::cout << "Choose Player 2 type (1. Human, 2. Random Computer): ";
        std::cin >> type2;

        while (type2 != 1 && type2 != 2)
        {
            std::cout << "Invalid choice. Enter 1 or 2: ";
            std::cin >> type2;
        }

        std::shared_ptr<bgf::Player<char>> player2;

        if (type2 == 1)
            player2 = std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
        else
            player2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');

        return { player1, player2 };
    }

    std::optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char>& player)
    {
        int x, y;

        std::cout << player.get_name() << " (" << player.get_symbol()
            << "), enter row and col (0 to 4): ";

        if (!(std::cin >> x >> y))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            return std::nullopt;
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }

    void playDiamondGame()
    {
        auto board = std::make_shared<DiamondBoard>();
        auto ui = std::make_shared<DiamondUI>();

        auto players = ui->setup_players();

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    }

}
