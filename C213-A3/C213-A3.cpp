#include <iostream>
#include "MemoryGame.h"
#include "NumericalGame.h"
#include "4x4Game.h"
#include "FiveByFiveGame.h"
#include "MisereGame.h"
#include "WordGame.h"
#include "DiamondGame.h"
#include "pyramidGame.h"
#include "SUS_Game.h"
#include "InfinityGame.h"
#include "FourInARowGame.h"

using namespace std;

enum enGameChoice {SUS_Game = 1 , Game4In_aRow = 2 , Game5x5 = 3, GameWord = 4,GameMisere = 5, Diamond = 6, Game4X4 = 7
	, Pyramid = 8 , NumericalGame = 9, InfinityGame = 10 , MemoryGame = 11, enExit = 12 };

void printGamesMenu()
{
	system("cls");

	cout << "=============================================\n";
	cout << "\t\tGames Menu";
	cout << "\n=============================================\n\n";
	cout << "[1]  SUS Tic-Tac-Toe\n";
	cout << "[2]  Four In A Row\n";
	cout << "[3]  5X5 Tic-Tac-Toe\n";
	cout << "[4]  Word Tic-Tac-Toe\n";
	cout << "[5]  Misere Tic-Tac-Toe\n";
	cout << "[6]  Diamond Tic-Tac-Toe\n";
	cout << "[7]  4X4 Tic-Tac-Toe\n";
	cout << "[8]  Pyramid Tic-Tac-Toe\n";
	cout << "[9]  Numerical Tic-Tac-Toe\n";
	cout << "[10] Infinity Tic-Tac-Toe\n";
	cout << "[11] Memory Tic-Tac-Toe\n";
	cout << "[12] Exit Program\n";
	cout << "\n=============================================\n";
}

short readGameChoice()
{
	short GameChoice;

	cout << "\nEnter your choice...?\n";
	cin >> GameChoice;

	while (GameChoice < 1 || GameChoice >12)
	{
		cout << "\nEnter your choice \"It must be from 1 to 12\"...?\n";
		cin >> GameChoice;
	}

	return GameChoice;
}

void startGame()
{
	bool addAnotherGame = true;
	int userChoice;

	while (addAnotherGame)
	{
		printGamesMenu();
		userChoice = enGameChoice(readGameChoice());

		switch (userChoice)
		{
		case SUS_Game:
		{
			SUSBoardGame::playSUSGame();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case Game4In_aRow:
		{
			FourInARowBoardGame::playFourInARowGame();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case Game5x5:
		{
			FiveByFiveGame::play_five_by_five_game();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case GameWord:
		{
			WordGame::play_Word_game();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case GameMisere:
		{
			MisereGame::playMisereGame();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case Diamond:
		{
			DiamondGame::playDiamondGame();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case Game4X4:
		{
			FourByFourGame::play4x4Game();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case Pyramid: 
		{
			PyramidGame::playPyramidGame();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case NumericalGame:
		{
			numericalGame::play_numerical_game();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case InfinityGame :
		{
			Infinity::play_Infinity_Game();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case MemoryGame:
		{
			memoryGame::play_memory_game();
			cout << "\nPress enter to return to the main menu";
			cin.ignore();
			cin.get();
			break;
		}
		case enExit:
			addAnotherGame = false;
			break;
		}
	}
}

int main()
{
	startGame();
	return 0;
}