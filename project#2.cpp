#include <iostream>
#include <cstdlib>
#include <ctime>

enum enOperationType { addition = 1, subtraction = 2, multiplication = 3, division = 4, mixOp = 5 };
enum enDifficultyLevel { easy = 1, medium = 2, hard = 3, mixDiff = 4 };
enum enPassFail { pass = 1, fail = 2 };


struct stQuestion
{   
    int num1;
    int num2;
    enOperationType questionType;
    enDifficultyLevel questionDifficulty;
    int answer;
};

struct stQuiz
{
    stQuestion questionsList[100];
    unsigned short questionCount;
    enDifficultyLevel questionDifficulty;
    enOperationType operationType;
    unsigned short rightAnswers;
    unsigned short wrongAnswers;
    std::string result;
};

int randomNumber(int from, int to)
{
    return rand() % (to - from + 1) + from;
}

unsigned short readNumberOfQuestions()
{
    unsigned short questionCount = 0;
    do
    {
        std::cout  << "Enter # of mathematical questions to answer (1-100): ";
        std::cin >> questionCount;
    } while (questionCount <= 0);
    
    return questionCount;
}

enDifficultyLevel readDifficultyLevel()
{
    unsigned short difficultyLevel = 0;
    do
    {
        std::cout << "Enter difficulty level (Easy: [1], Medium: [2], Hard: [3], Mix: [4]): ";
        std::cin >> difficultyLevel;
    } while (difficultyLevel < 1 || difficultyLevel > 4);
    
    return enDifficultyLevel(difficultyLevel);
}

enOperationType readOperationType()
{
    unsigned short operationType = 0;
    do
    {
        std::cout << "Enter operation type (Addition: [1], Subtraction: [2], Multiplication: [3], Division: [4], Mix: [5]): ";
        std::cin >> operationType;
    } while (operationType < 1 || operationType > 5);
    
    return enOperationType(operationType);
}

enPassFail passOrFail(stQuiz quiz)
{
    return quiz.wrongAnswers > quiz.rightAnswers ? enPassFail::fail : enPassFail::pass;
}

enDifficultyLevel getRandomDifficulty()
{

    return enDifficultyLevel(randomNumber(1, 3));

}

enOperationType getRandomOperationType()
{

    return enOperationType(randomNumber(1, 4));

}

int generateNumber(enDifficultyLevel difficultyLevel)
{
    switch(difficultyLevel)
    {
        case enDifficultyLevel::easy:
            return randomNumber(1, 20);
        case enDifficultyLevel::medium:
            return randomNumber(20, 50);
        case enDifficultyLevel::hard:
            return randomNumber(50, 100);
        case enDifficultyLevel::mixDiff:
            return randomNumber(1, 100);
        default:
            return 1;
    }
}

int calculate(int num1, int num2, enOperationType operationType)
{
    switch(operationType)
    {
        case enOperationType::addition:
            return num1 + num2;
        case enOperationType::subtraction:
            return num1 - num2;
        case enOperationType::multiplication:
            return num1 * num2;
        case enOperationType::division:
        {

            return num2 == 0 ? 0 : num1 / num2;

        }
        
        default:
            return 0;
    }
}

char getOperationSymbol(enOperationType opType)
{
    switch(opType)
    {
        case enOperationType::addition: return '+';
        case enOperationType::subtraction: return '-';
        case enOperationType::multiplication:return '*';
        case enOperationType::division:return '/';
        default: return '?';
    }
}

std::string getDifficultyName(enDifficultyLevel difficultyLevel)
{
    std::string difficultyLevels[4] = {"Easy", "Medium", "Hard", "Mix"};
    return difficultyLevels[difficultyLevel - 1];
}

std::string getOperationTypeName(enOperationType operationType)
{
    std::string operations[5] = {"Addition", "Subtraction", "Multiplication", "Division", "Mix"};
    return operations[operationType - 1];
}

std::string getResultName(stQuiz quiz)
{
    return passOrFail(quiz) == enPassFail::fail ? "FINAL RESULT: FAIL" : "FINAL RESULT: PASS";
}

stQuestion generateQuestions(enDifficultyLevel difficultyLevel, enOperationType operationType)
{

    stQuestion question;

    if(difficultyLevel == enDifficultyLevel::mixDiff)
        difficultyLevel = getRandomDifficulty();
    
    if(operationType == enOperationType::mixOp)
        operationType = getRandomOperationType();

    question.num1 = generateNumber(difficultyLevel);
    question.num2 = generateNumber(difficultyLevel);

    question.questionType = operationType;
    question.questionDifficulty = difficultyLevel;

    question.answer = calculate(question.num1, question.num2, question.questionType);

    return question;
}   

bool checkAnswer(stQuiz quiz, int questionNumber, int answer)
{
    return answer == quiz.questionsList[questionNumber].answer;
}

void displayQuizResults(stQuiz quiz)
{
    std::cout << "\n_________________________________\n";
    std::cout << quiz.result;
    std::cout << "\n_________________________________\n";

    std::cout << "# of questions: " << quiz.questionCount << "\n";
    std::cout << "Questions Difficulty: " << getDifficultyName(quiz.questionDifficulty) << std::endl;
    std::cout << "Operation Type(s): " << getOperationTypeName(quiz.operationType) << "\n";
    std::cout << "Number of correct answers: " << quiz.rightAnswers << "\n";
    std::cout << "Number of wrong answers: " << quiz.wrongAnswers << "\n";
    std::cout << "_________________________________" << std::endl;
}

void displayQuestion(stQuiz quiz, unsigned short questionNumber)
{

    std::cout << quiz.questionsList[questionNumber].num1 << "\n";
    std::cout << "\t" << getOperationSymbol(quiz.questionsList[questionNumber].questionType) << "\n";
    std::cout << quiz.questionsList[questionNumber].num2 << "\n";
    std::cout << "______________" << std::endl;

}

void askQuestionsAndCorrectAnswers(stQuiz &quiz)
{

    unsigned short correctAnswers = 0, wrongAnswers = 0;
    int userAnswer;

    for (unsigned short questionNumber = 0; questionNumber < quiz.questionCount; questionNumber++)
    {
        std::cout << "\n\nQuestion[" << questionNumber + 1 << "/" << quiz.questionCount << "]\n\n";

        
        displayQuestion(quiz, questionNumber);
        
        std::cin >> userAnswer;

        if(checkAnswer(quiz, questionNumber, userAnswer))
        {
            system("color 2F");
            std::cout << "\n_________________\n";
            std::cout << "CORRECT ANSWER!";
            std::cout << "\n_________________" << std::endl;
            correctAnswers++;
        }
        else
        {
            system("color 4F");
            std::cout << "\n_________________\n";
            std::cout << "WRONG ANSWER!";
            std::cout << "\n_________________\n";
            std::cout << "The correct answer is: " << quiz.questionsList[questionNumber].answer << std::endl;
            wrongAnswers++;
        }
    }
    
    quiz.rightAnswers = correctAnswers;
    quiz.wrongAnswers = wrongAnswers;
    quiz.result = getResultName(quiz);

}

void playGame(stQuiz quiz)
{

    quiz.questionCount = readNumberOfQuestions();
    quiz.questionDifficulty = readDifficultyLevel();
    quiz.operationType = readOperationType();

    for (int questionNumber = 0; questionNumber < quiz.questionCount; questionNumber++)
    {
        quiz.questionsList[questionNumber] = generateQuestions(quiz.questionDifficulty, quiz.operationType);
    }
    
    askQuestionsAndCorrectAnswers(quiz);


    if (passOrFail(quiz) == enPassFail::pass)
    {
        system("color 2F");
    }
    else
    {
        system("color 4F");
    }

    displayQuizResults(quiz);
}

void resetScreen()
{

    system("cls");
    system("color 0F");

}

void startGame()
{   
    stQuiz quiz;
    char playAgain = 'Y';

    do
    {
        resetScreen();
        playGame(quiz);

        std::cout << "\nWould you like to play again (Y/N)?: ";
        std::cin >> playAgain;
        
    } while (playAgain == 'Y' || playAgain == 'y');
}

int main()
{
    srand((unsigned)time(NULL));
    startGame();
    
    return 0;
}