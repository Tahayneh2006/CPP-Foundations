#include <iostream>
#include <cstdlib>
#include <ctime>

enum enRockPaperScissors{rock = 1, paper = 2, scissors = 3};
enum enWinner { player1 = 1, computer = 2, draw = 3 };

struct stGameResults
{
    unsigned short gameRounds;
    unsigned short playerWins;
    unsigned short computerWins;
    unsigned short draws;
    std::string winner;

};

struct stRoundInfo
{
    unsigned short roundNumber;
    enRockPaperScissors playerChoice;
    enRockPaperScissors computerChoice;
    enWinner winner;         
    std::string winnerName;
};

int randomNumber(int from, int to)
{

    return rand() % (to - from + 1) + from;

}

unsigned short readNumberOfRounds(const std::string message, unsigned short from, unsigned short to)
{

    int num = 0;

    do
    {
    
        std::cout << message;
        std::cin >> num;

    } while(num < from || num > to);

    return num;

}

std::string tabs(unsigned short numberOfTabs)
{

    std::string tabcount = "";

    for (int i = 0; i < numberOfTabs; i++)
    {
        tabcount += "\t";
    }
    
    return tabcount;

}

std::string getChoiceName(enRockPaperScissors choice)
{

    std::string choices[3] = {"Rock", "Paper", "Scissors"};
    return choices[choice - 1];

}

std::string getWinnerName(enWinner winner)
{

    std::string players[3] = {"Player1", "Computer", "Draw"};
    return players[winner - 1];

}

enWinner roundWinner(stRoundInfo roundInfo)
{   

    if(roundInfo.computerChoice == roundInfo.playerChoice)
        return enWinner::draw;

    switch (roundInfo.playerChoice)
    {
    case enRockPaperScissors::rock:
        return (roundInfo.computerChoice == enRockPaperScissors::paper) ? enWinner::computer : enWinner::player1;
    case enRockPaperScissors::paper:
        return (roundInfo.computerChoice == enRockPaperScissors::scissors) ? enWinner::computer : enWinner::player1;
    case enRockPaperScissors::scissors:
        return (roundInfo.computerChoice == enRockPaperScissors::rock) ? enWinner::computer : enWinner::player1;

    }

}

enWinner gameWinner(short playerWins, short computerWins)
{
    if (playerWins > computerWins)return enWinner::player1;
    else if (computerWins > playerWins) return enWinner::computer;
    else return enWinner::draw;
}

enRockPaperScissors getPlayerChoice()
{

    unsigned short int playerChoice = 0;

    do
    {
        
        std::cout << "Enter your choice (Rock: [1], Paper: [2], Scissors: [3]): ";
        std::cin >> playerChoice;

    } while (playerChoice < 1 || playerChoice > 3);
    
    
    return enRockPaperScissors(playerChoice);
}

enRockPaperScissors getComputerChoice()
{

    return enRockPaperScissors(randomNumber(1, 3));

}

void displayGameOverScreen()
{

    std::cout << tabs(4) << "__________________________________________________________\n";
    std::cout << tabs(6) << "+++ G a m e  O v e r +++\n";
    std::cout << tabs(4) << "__________________________________________________________\n" << std::endl;
}

void displayMatchResults(stGameResults gameResults)
{

    displayGameOverScreen();

    std::cout << tabs(4) << "______________________[Game Results]______________________\n";
    std::cout << tabs(4) << "Game rounds" << tabs(2) << ": " << gameResults.gameRounds << "\n";   
    std::cout << tabs(4)  << "Computer wins" << tabs(2) << ": " << gameResults.computerWins << "\n";
    std::cout << tabs(4)  << "Player wins"  << tabs(2) << ": " << gameResults.playerWins << "\n";
    std::cout << tabs(4)  << "Draws"  << tabs(3) << ": " << gameResults.draws << std::endl;
    std::cout << tabs(4) << "Winner" << tabs(3) << ": " << gameResults.winner << std::endl;
    std::cout << tabs(4) << "___________________________________________________________\n";
}   

void displayRoundResults(stRoundInfo roundInfo)
{
    std::cout << "\n____________ Round [" << roundInfo.roundNumber << "] ____________\n\n";
    std::cout << "Player1 Choice: " << getChoiceName(roundInfo.playerChoice) << std::endl;
    std::cout << "Computer Choice: " << getChoiceName(roundInfo.computerChoice) << std::endl;
    std::cout << "Round Winner   : [" << roundInfo.winnerName << "]\n";
    std::cout << "_________________________________________\n" << std::endl;
}

void applyRoundColorAndSound(enWinner winner)
{
    switch (winner)
    {
        case enWinner::player1:
            system("color 2F");
            break;
            
        case enWinner::computer:
            system("color 4F");
            std::cout << '\a';
            break;
            
        case enWinner::draw:
            system("color 6F");
            break;
    }
}

stGameResults playGame(unsigned short roundCount)
{
    stRoundInfo roundInfo;
    unsigned short playerWins = 0, computerWins = 0, draws = 0;

    for (unsigned short gameRound = 1; gameRound <= roundCount; gameRound++)
    {
        std::cout << "\nRound [" << gameRound << "] begins:\n";
        roundInfo.roundNumber = gameRound;
        roundInfo.playerChoice = getPlayerChoice();
        roundInfo.computerChoice = getComputerChoice();
        roundInfo.winner = roundWinner(roundInfo);
        roundInfo.winnerName = getWinnerName(roundInfo.winner);

        applyRoundColorAndSound(roundInfo.winner);

        if (roundInfo.winner == enWinner::player1)
            playerWins++;
        else if (roundInfo.winner == enWinner::computer)
            computerWins++;
        else
            draws++;

        displayRoundResults(roundInfo);
    }

    enWinner matchWinner = gameWinner(playerWins, computerWins);
    applyRoundColorAndSound(matchWinner);

    return { roundCount, playerWins, computerWins, draws, getWinnerName(matchWinner) };
}

void startGame()
{

char playAgain = 'Y';

    do
    {
        system("cls");
        system("color 0F");
        stGameResults gameResults = playGame(readNumberOfRounds("Enter # of rounds to play (1-10): ", 1, 10)); 
        displayMatchResults(gameResults);

        std::cout << "\nDo you want to play again? (Y/N): ";
        std::cin >> playAgain;

    } while (playAgain == 'Y' || playAgain == 'y');


}


int main()
{

    srand((unsigned)time(NULL));
    
    startGame();


    return 0;
}