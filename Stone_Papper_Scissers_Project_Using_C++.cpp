#include <iostream>
#include <cstdlib>
using namespace std;

enum enWinner {Player = 1, Computer = 2, Draw = 3};
enum enGameChoice {Stone = 1, Paper = 2, Scissors = 3};

struct stRoundInfo
{
    short RoundNum = 0;
    enGameChoice PlayerChoice;
    enGameChoice ComputerChoice;
    enWinner Winner;
    string WinnerName = "";
};

struct stGameResult
{
    short TotalRound = 0;
    short PlayerCount = 0;
    short ComputerCount = 0;
    short DrawCount = 0;
    enWinner WinnerGame;
    string WinnerGameName = "";
};

short RandNumber(short From, short To)
{
    int Random = rand() % (To - From + 1) + From;
    return Random;
}

short AskHowManyRounds()
{
    short Number = 0;
    do
    {
        cout << "\nHow Many Rounds 1 To 10 :" << endl;
        cin >> Number;
    } while (Number < 1 || Number > 10);

    return Number;
}

enGameChoice ReadPlayerChoice()
{
    short tool = 0;
    do
    {
        cout << "\nYour choice [1]:Stone,[2]:Paper,[3]Scissors :";
        cin >> tool;

    } while (tool < 1 || tool > 3);
    return (enGameChoice)tool;
}

enGameChoice GetComputerChoice()
{
    return (enGameChoice)RandNumber(1, 3);
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
    if (RoundInfo.PlayerChoice == RoundInfo.ComputerChoice)
        return enWinner::Draw;

    switch (RoundInfo.PlayerChoice)
    {
    case enGameChoice::Stone:
        if (RoundInfo.ComputerChoice == enGameChoice::Paper)
            return enWinner::Computer;
        break;

    case enGameChoice::Paper:
        if (RoundInfo.ComputerChoice == enGameChoice::Scissors)
            return enWinner::Computer;
        break;

    case enGameChoice::Scissors:
        if (RoundInfo.ComputerChoice == enGameChoice::Stone)
            return enWinner::Computer;
        break;

    }
     return enWinner::Player;

}

string GetWinnerName(enWinner Winner)
{
    string arr[] = { "Player1", "Computer", "No Winner" };
    return arr[Winner - 1];
}

string GetChoiceName(enGameChoice Choice)
{
    string arr[] = { "Stone", "Paper", "Scissors" };
    return arr[Choice - 1];
}

void ScreenColor(enWinner Winner)
{
    switch (Winner)
    {
    case enWinner::Player:
        system("color 2F");
        break;
    case enWinner::Computer:
        system("color 4F");
        cout << "\a";
        break;
    default: 
        system("color 6F");
        break;
    }
}

string Tabs(short TabsNumber)
{
    string t = "";
    for (short i = 0; i < TabsNumber; i++)
    {
        t += '\t';
    }
    return t;
}

void PrintRoundScreen(stRoundInfo RoundInfo)
{
    cout << "\n________________Round [" << RoundInfo.RoundNum << "] ________________\n\n";
    cout << "Player1 Choice  : " << GetChoiceName(RoundInfo.PlayerChoice) << endl;
    cout << "Computer Choice : " << GetChoiceName(RoundInfo.ComputerChoice) << endl;
    cout << "Round Winner    : [" << RoundInfo.WinnerName << "]" << endl;
    cout << "_________________________________________" << endl;
    ScreenColor(RoundInfo.Winner);
}

void EndGameScreen()
{
    cout << "\n\n" << Tabs(2) <<"_______________________________________________________\n\n";
    cout << Tabs(2) <<"                 ++++ G a m e  O v e r ++++\n";
    cout << Tabs(2) <<"_______________________________________________________\n\n";
}

enWinner WhoWonTheGame(stGameResult GameResult)
{
    if (GameResult.PlayerCount > GameResult.ComputerCount)
        return enWinner::Player;
    else if (GameResult.PlayerCount < GameResult.ComputerCount)
        return enWinner::Computer;
    else return enWinner::Draw;

}

stGameResult FillGameResult(short TotalRounds, short PlayerWonNum, short ComputerWonNum, short DrawCount)
{
    stGameResult GameResult;
    GameResult.TotalRound = TotalRounds;
    GameResult.PlayerCount = PlayerWonNum;
    GameResult.ComputerCount = ComputerWonNum;
    GameResult.DrawCount = DrawCount;
    GameResult.WinnerGame = WhoWonTheGame(GameResult);
    GameResult.WinnerGameName = GetWinnerName(GameResult.WinnerGame);
    return GameResult;
}


void EndGameResult(stGameResult GameResult)
{
    cout << Tabs(2) <<"______________________[ Game Results ]___________________\n\n";
    cout << Tabs(2) <<"Game Rounds        : " << GameResult.TotalRound << endl;
    cout << Tabs(2) <<"Player 1 Won Times : " << GameResult.PlayerCount << endl;
    cout << Tabs(2) <<"Computer Won Times : " << GameResult.ComputerCount << endl;
    cout << Tabs(2) <<"tDraw Times        : " << GameResult.DrawCount << endl;
    cout << Tabs(2) <<"Draw Times         : " << GameResult.WinnerGameName << endl;
    cout << Tabs(2) <<"_______________________________________________________\n\n";
    ScreenColor(GameResult.WinnerGame);
}

stGameResult PlayGame(short HowManyRounds)
{
    stRoundInfo RoundInfo;
    short PlayerCount = 0, ComputerCount = 0, DrawCount = 0;


    for (int Round = 1; Round <= HowManyRounds; Round++)
    {
        cout << "\nRound [" << Round << "] begins\n\n";
        RoundInfo.RoundNum = Round;
        RoundInfo.PlayerChoice = ReadPlayerChoice();
        RoundInfo.ComputerChoice = GetComputerChoice();
        RoundInfo.Winner = WhoWonTheRound(RoundInfo);
        RoundInfo.WinnerName = GetWinnerName(RoundInfo.Winner);

        if (RoundInfo.Winner == enWinner::Player)
            PlayerCount++;
        else if (RoundInfo.Winner == enWinner::Computer)
            ComputerCount++;
        else
            DrawCount++;

        PrintRoundScreen(RoundInfo);
    }
    return FillGameResult(HowManyRounds, PlayerCount, ComputerCount, DrawCount);

}

void ResetScreen()
{
    system("cls");
    system("color 0F");
}

void StartGame()
{
    char startPlay = 'y';
    do
    {
        ResetScreen();
        stGameResult GameResult = PlayGame(AskHowManyRounds());
        EndGameScreen();
        EndGameResult(GameResult);
        cout << Tabs(2) <<"Do you want to Play Again Y/N? :";
        cin >> startPlay;
    } while (startPlay == 'y' || startPlay == 'Y');

}

int main()
{
    srand((unsigned)time(NULL));
    StartGame();
    return 0;
}