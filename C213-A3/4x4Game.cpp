#include "4x4Game.h"

#include <cmath>

namespace FourByFourGame {

    //========================= 4X4Board =========================

    bool FourByFourBoard::has_three_in_a_line(char symbol) const 
    {
        short rowSum = 0, colSum =0;

        for (int i = 0; i <= 3; i++) // check rows & col
        {
            rowSum = 0;
            colSum = 0;

            for (int j = 0; j <= 3; j++)
            {
                if (board[i][j] == symbol) rowSum++;
                else rowSum = 0;

                if (board[j][i] == symbol) colSum++;
                else colSum = 0;

                if (rowSum == 3 || colSum == 3) return true;
            }
        }

        int DiagSum = 0, Diag2Sum = 0, Diag3Sum = 0;

        for (int i = 0; i <= 3;i++) //check diagonal
        {
             //major diagonal
            if (board[i][i] == symbol) DiagSum++;
            else DiagSum = 0;

            //other diagonals
            if (i != 3)
            {
                if (board[i + 1][i] == symbol) Diag2Sum++;
                else Diag2Sum = 0;

                if (board[i][i + 1] == symbol) Diag3Sum++;
                else Diag3Sum = 0;
            }

            if (DiagSum == 3 || Diag2Sum == 3 || Diag3Sum == 3) return true;
        }

        int AntiDiagSum = 0, AntiDiag2Sum = 0, AntiDiag3Sum = 0;

        for (int i = 0; i <= 3; i++) // check anti-diagonals
        {
            // major anti-diagonal
            if (board[i][3 - i] == symbol) AntiDiagSum++;
            else AntiDiagSum = 0;

            // other anti-diagonals
            if (i != 3)
            {
                if (board[i][2 - i] == symbol) AntiDiag2Sum++;
                else AntiDiag2Sum = 0;

                if (board[i + 1][3 - i] == symbol) AntiDiag3Sum++;
                else AntiDiag3Sum = 0;
            }

            if (AntiDiagSum == 3 || AntiDiag2Sum == 3 || AntiDiag3Sum == 3) return true;
        }

        return false;
    }

    FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, blank) 
    {
        for (int i = 0; i <= 3; i++)  (i % 2 == 0 ? board[0][i] = 'O' : board[0][i] = 'X');
        for (int i = 0; i <= 3; i++)  (i % 2 == 0 ? board[3][i] = 'X' : board[3][i] = 'O');
    }

    bool FourByFourBoard::update_board(const bgf::Move<char>& move) 
    {
        int x = move.get_x();
        int y = move.get_y();
 
        if (move.has_origin())
        {
            int from_x = *move.get_from_x();
            int from_y = *move.get_from_y();
            int dx = std::abs(x - from_x), dy = std::abs(y - from_y);

            if (in_bounds(x, y) && in_bounds(from_x, from_y))
            {
                if (board[from_x][from_y] != blank && board[from_x][from_y] == move.get_symbol())
                {
                    if (board[x][y] == blank)
                    {
                        if (dx + dy == 1)
                        {
                            board[x][y] = move.get_symbol();
                            board[from_x][from_y] = blank;
                            n_moves++;
                            return true;
                        }
                    }
                }
            }
        }
        
        return false;
    }

    bool FourByFourBoard::is_win(const bgf::Player<char>& player) const 
    {
        return has_three_in_a_line(player.get_symbol());
    }

    std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const 
    {
        std::vector<bgf::Move<char>> valid;
        const int dr[4] = { -1, 1, 0, 0 };
        const int dc[4] = { 0, 0, -1, 1 };

        for (int r = 0; r < 4; ++r) 
        {
            for (int c = 0; c < 4; ++c) 
            {
                if (board[r][c] != symbol) continue;

                for (int k = 0; k < 4; ++k) 
                {
                    int nr = r + dr[k];
                    int nc = c + dc[k];
                    if (in_bounds(nr, nc) && board[nr][nc] == blank) 
                    {
                        valid.emplace_back(nr, nc, symbol, r, c);
                    }
                }
            }
        }

        return valid;
    }

    bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const
    {
        if (has_three_in_a_line('X') || has_three_in_a_line('O'))  return false;

        return get_valid_moves(player.get_symbol()).empty();
    }

    
    //========================= 4X4UI =============================


    FourByFourUI::FourByFourUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players() {
        std::string name1 = prompt_player_name("Player 1 (X)");
        std::cout << "Choose Player 1 type (1. Human, 2. Random Computer): ";
        int type1;
        std::cin >> type1;

        while (type1 != 1 && type1 != 2) {
            std::cout << "Invalid choice. Choose Player 1 type (1. Human, 2. Random Computer): ";
            std::cin >> type1;
        }

        std::shared_ptr<bgf::Player<char>> player1;
        switch (type1) {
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
        std::cin >> type2;

        while (type2 != 1 && type2 != 2) {
            std::cout << "Invalid choice. Choose Player 2 type (1. Human, 2. Random Computer): ";
            std::cin >> type2;
        }

        std::shared_ptr<bgf::Player<char>> player2;
        switch (type2) {
        case 1:
            player2 = std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
            break;
        case 2:
            player2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');
            break;
        }

        return { player1, player2 };
    }

    std::optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player) {
        int from_x = 0, from_y = 0, to_x = 0, to_y = 0;

        std::cout << player.get_name() << " (" << player.get_symbol()
            << "), enter piece position (from_row from_col): ";
        if (!(std::cin >> from_x >> from_y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        std::cout << "Enter target cell (to_row to_col): ";
        if (!(std::cin >> to_x >> to_y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
    }



    //free function to run the game
    void play4x4Game() 
    {
        auto board = std::make_shared<FourByFourBoard>();
        auto ui = std::make_shared<FourByFourUI>();
        auto players = ui->setup_players();

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    }

} 

