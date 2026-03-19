#include <iostream>
#include <cstdlib>

using namespace std;

enum enTaps { Stone = 1, Paper = 2, Scissor = 3 };

enum enColor { Red = 1, Yellow = 2, Green = 3, Black = 4 };

//enum enRoundWinner { winner = 1, Neutral = 2, loser = 3 };

struct stGameResult
{
	short GameRoundLength = 0;
	short PlayerRoundWonLength = 0;
	short ComputerRoundWonLength = 0;
	short DrawTimesLength = 0;
	string IsPlayerWin = "";
};

int ReadPositiveNumberFromTo(string Message, int From, int To)
{
    int Number = 0;

	do
	{
		cout << Message;
		cin >> Number;
	} while (Number < From && Number > To);
	return Number;
}

int RandomNumberFromTo(int From, int To)
{
	return rand() % (To - From + 1) + From;
}

string Taps(int Number)
{
	if (Number == 1)
	{
		return "Stone";
	}
	else if (Number == 2)
	{
		return "Paper";
	}
	else if (Number == 3)
	{
		return "Scissor";
	}
}

void EnterNumberOfGameRounds(stGameResult& stGame)
{
	stGame.GameRoundLength = ReadPositiveNumberFromTo("How Many Rounds 1 to 10 ? ", 1, 10);
}

void GameColors(enColor GameRoundResultWithColor)
{
	switch (GameRoundResultWithColor)
	{
	case enColor::Red:
		system("color CF");
		break;
	case enColor::Green:
		system("color AF");
		break;
	case enColor::Yellow:
		system("color EF");
		break;
	case enColor::Black:
		system("color 0F");
		break;
	default:
		system("color 0F");
	}
}

string CalculateRound(stGameResult& stGame,string PlayerChoiec, string ComputerChoiec)
{
	if (PlayerChoiec == ComputerChoiec)
	{
		GameColors(enColor::Yellow);
		stGame.DrawTimesLength++;
		return "Neutral";
	}
	else if (PlayerChoiec == "Stone" && ComputerChoiec == "Scissor")
	{
		stGame.PlayerRoundWonLength++;
		GameColors(enColor::Green);
		return "Winner";
	}
	else if (PlayerChoiec == "Stone" && ComputerChoiec == "Paper")
	{
		GameColors(enColor::Red);
		cout << "\a";
		stGame.ComputerRoundWonLength++;
		return "loser";
	}
	else if (PlayerChoiec == "Scissor" && ComputerChoiec == "Stone")
	{
		GameColors(enColor::Red);
		cout << "\a";
		stGame.ComputerRoundWonLength++;
		return "loser";
	}
	else if (PlayerChoiec == "Stone" && ComputerChoiec == "Scissor")
	{
		GameColors(enColor::Green);
		stGame.PlayerRoundWonLength++;
		return "Winner";
	}
	else if (PlayerChoiec == "Stone" && ComputerChoiec == "Paper")
	{
		GameColors(enColor::Red);
		cout << "\a";
		stGame.ComputerRoundWonLength++;
		return "loser";
	}
	else if (PlayerChoiec == "Paper" && ComputerChoiec == "Scissor")
	{
		GameColors(enColor::Red);
		cout << "\a";
		stGame.ComputerRoundWonLength++;
		return "loser";
	}
	else if (PlayerChoiec == "Paper" && ComputerChoiec == "Stone")
	{
		GameColors(enColor::Green);
		stGame.PlayerRoundWonLength++;
		return "Winner";
	}
	else
	{
		GameColors(enColor::Yellow);
		stGame.DrawTimesLength++;
		return "Neutral";
	}
}

void DisplayGameResult(int roundLength, string PlayerChoiec,string ComputerChoiec, string RoundWinner)
{
	cout << "\n----------------------------- Round [" << roundLength + 1 << "] -----------------------------\n";
	cout << "Player1 Choiec  : " << PlayerChoiec<<"\n";
	cout << "Computer Choiec : " << ComputerChoiec<<"\n";
	cout << "Round Winner    : " << RoundWinner <<"\n";
	cout << "\n--------------------------------------------------------------------------------------------\n";
}

void GameRound(stGameResult& stGame, short GameRoundLength)
{ 
	string PlayerTap = Taps(ReadPositiveNumberFromTo("Your Choice: [1]:Stone, [2]:Paper, [3]:Scissor ? ", 1, 3));
	string ComputerTap = Taps(RandomNumberFromTo(1,3));
	string RoundWinner = CalculateRound(stGame, PlayerTap, ComputerTap);

	DisplayGameResult(GameRoundLength, PlayerTap, ComputerTap, RoundWinner);

}

void HeaderGameResult()
{
	cout << "\n\n\t\t\t--------------------------------------------------------------------------------------------\n";
	cout << "\n\t\t\t\t\t    +++  G A M E O V E R  +++";
	cout << "\n\n\t\t\t--------------------------------------------------------------------------------------------\n\n";
	cout << "\n\n\t\t\t-------------------------------------- [ Game Result ] --------------------------------------\n\n";
}

void PrintFinalGameResult(stGameResult stGame)
{
	HeaderGameResult();

	cout << "\t\t\tGame Rounds        : " << stGame.GameRoundLength << "\n";
	cout << "\t\t\tPlayer1 Won times  : " << stGame.PlayerRoundWonLength << "\n";
	cout << "\t\t\tComputer Won times : " << stGame.ComputerRoundWonLength << "\n";
	cout << "\t\t\tDraw Times         : " << stGame.DrawTimesLength << "\n";
	cout << "\t\t\tFinal Winner       : " << stGame.IsPlayerWin << "\n";
	cout << "\t\t\t--------------------------------------------------------------------------------------------\n";

}

string CalculateFinalWinner(short PlayerRoundWonLength, short ComputerRoundWonLength)
{
	if (PlayerRoundWonLength > ComputerRoundWonLength)
	{
		GameColors(enColor::Green);
		return "You are a winner";
	}
	else if (PlayerRoundWonLength < ComputerRoundWonLength)
	{
		GameColors(enColor::Red);
		return "Computer";
	}
	else
	{
		GameColors(enColor::Yellow);
		return "Neutral";
	}
}

void StartRoundGame()
{
	stGameResult stGame;

	GameColors(enColor::Black);
	EnterNumberOfGameRounds(stGame);

	for (int i = 0; i < stGame.GameRoundLength; i++)
	{

		GameRound(stGame, i);
	}

	stGame.IsPlayerWin = CalculateFinalWinner(stGame.PlayerRoundWonLength, stGame.ComputerRoundWonLength);

	PrintFinalGameResult(stGame);
}

void RestGame()
{
	char reGame = ' ';
	
	do
	{
		cout << "\t\t\tDo you want to play again ? Y / N ? ";
		cin >> reGame;
		cout << endl << endl;

		if (reGame == 'Y' || reGame == 'y')
			StartRoundGame();

	} while (reGame == 'Y'|| reGame == 'y');

	GameColors(enColor::Black);
}

void SartGame()
{
	StartRoundGame();
	RestGame();
}

int main()
{
    srand((unsigned)time(NULL)); 
	
	SartGame();

	return 0;
}