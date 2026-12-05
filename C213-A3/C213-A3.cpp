#include <iostream>
#include "MemoryGame.h"
#include "NumericalGame.h"

using namespace std;

enum enGameChoice { NumericalGame = 1, MemoryGame , enExit };

void printGamesMenu()
{
	system("cls");

	cout << "=============================================\n";
	cout << "\t\tGame Menu";
	cout << "\n=============================================\n\n";
	cout << "[1] Numerical Tic-Tac-Toe\n";
	cout << "[2] Memory Tic-Tac-Toe\n";
	cout << "[3] Exit Program\n";
	cout << "\n=============================================\n";
}

short readGameChoice()
{
	short GameChoice;

	cout << "\nEnter your choice...?\n";
	cin >> GameChoice;

	while (GameChoice < 1 || GameChoice >3)
	{
		cout << "\nEnter your choice \"It must be from 1 to 19\"...?\n";
		cin >> GameChoice;
	}

	return GameChoice;
}

void startGame()
{
	int userChoice = enGameChoice(readGameChoice());
	bool addAnotherGame = true;

	while (addAnotherGame)
	{
		switch (userChoice)
		{
		case NumericalGame:
		{

			break;
		}
		case MemoryGame:
		{
			runMemoryGame();
			break;
		}
		default:
			break;
		}
	}
}

int main()
{
	startGame();
	return 0;
}