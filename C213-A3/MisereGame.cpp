#include "MisereGame.h"

#include <iostream>
#include <limits>
#include <string>

 namespace MisereGame
{
    MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, blank)
    {
    }

    bool MisereBoard::has_three_in_a_line(char symbol) const
    {
        for (int i = 0; i < 3; i++)
        {
            if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
            {
                return true;
            }
            if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
            {
                return true;
            }
        }

        if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
        {
            return true;
        }

        if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        {
            return true;
        }

        return false;
    }

    bool MisereBoard::update_board(const bgf::Move<char>& move)
    {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y) || board[x][y] != blank)
        {
            return false;
        }

        board[x][y] = sym;
        n_moves++;
        return true;
    }

    bool MisereBoard::undo_move(const bgf::Move<char>& move)
    {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y) || board[x][y] == blank)
        {
            return false;
        }

        board[x][y] = blank;
        n_moves--;
        return true;
    }

    bool MisereBoard::is_win(const bgf::Player<char>& player) const
    {
        (void)player;
        return false;
    }

    bool MisereBoard::is_lose(const bgf::Player<char>& player) const
    {
        return has_three_in_a_line(player.get_symbol());
    }

    bool MisereBoard::is_draw(const bgf::Player<char>& player) const
    {
        (void)player;
        if (has_three_in_a_line('X') || has_three_in_a_line('O'))
        {
            return false;
        }
        return n_moves == 9;
    }

    std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const
    {
        return std::make_unique<MisereBoard>(*this);
    }

    std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const
    {
        std::vector<bgf::Move<char>> valid_moves;

        for (int r = 0; r < 3; r++)
        {
            for (int c = 0; c < 3; c++)
            {
                if (board[r][c] == blank)
                {
                    bgf::Move<char> move(r, c, symbol);
                    valid_moves.push_back(move);
                }
            }
        }

        return valid_moves;
    }

    MisereUI::MisereUI() : bgf::ConsoleUI<char>(3)
    {
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereUI::setup_players()
    {
        std::string name1 = prompt_player_name("Player 1 (X)");
        int type1 = 0;
        std::cout << "Choose Player 1 type (1. Human, 2. Random Computer): ";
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
        int type2 = 0;
        std::cout << "Choose Player 2 type (1. Human, 2. Random Computer): ";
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

    std::optional<bgf::Move<char>> MisereUI::get_human_move(const bgf::Player<char>& player)
    {
        int x = 0;
        int y = 0;

        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0 to 2): ";
        if (!(std::cin >> x >> y))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }

    void playMisereGame()
    {
        auto board = std::make_shared<MisereBoard>();
        auto ui = std::make_shared<MisereUI>();
        auto players = ui->setup_players();

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    }
}