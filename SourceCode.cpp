#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum enQuestionLevel {easy = 1, medium = 2, hard = 3, mix = 4};

enum enOperationType {add = 1, subtract = 2, multiply = 3, divide = 4, Mix = 5};


struct stUserInput
{
 short questionsNumber = 0 ;
 short inputLevel = 0 ;
 short InputOperation = 0;

};


struct stQuestionContent
{
 stUserInput inputs ;
 short number1 = 0 ;
 short number2 = 0 ;
 enQuestionLevel level ;
 enOperationType operation ;
 short operationResult  ;
 short userAnswer = 0 ;
};



struct stGameResult
{
 short questionsNumber = 0 ;
 short winTimes = 0 ;
 short loseTimes = 0 ;
 string level = "" ;
 char opType ='+' ;
};


 int readQuestionsNumber(string message)
{
 int number = 0 ;
 do
 {
  cout << message ;
  cin >> number ;
 }while (number < 0);

 return (int)number;
}




string newLine(short number)
{
 string newL = "" ;
 for(short i = 1 ; i <= number ; i++)
 {
  newL += "\n" ;
 }
 return newL ;
}




int RandomNumber(int From, int To)
{
 //Function to generate a random number
 int randNum = rand() % (To - From + 1) + From;
 return randNum;
}



enQuestionLevel readQuestionLevel(short level )
{
 //short level ;
 cout << "\nchoose level :\neasy[1] ,medium[2] ,hard[3] ,mix[4] ? ";
 cin >> level ;

 return (enQuestionLevel) level ;
}


enOperationType readOperationType(short operation)
{
 //short operation;
 cout << newLine(1) << "choose operation : \n" << "add[1], subtract[2] ,multiply[3] ,divide[4] ,mix[5] ? ";
 cin >> operation ;
 return (enOperationType) operation ;
}



stQuestionContent readQuestionInfo(stQuestionContent &QuestionContent)
{
 QuestionContent.inputs.questionsNumber = readQuestionsNumber("How many questions ? ") ;
 QuestionContent.inputs.inputLevel = readQuestionLevel(QuestionContent.inputs.inputLevel) ;
 QuestionContent.inputs.InputOperation = readOperationType(QuestionContent.inputs.InputOperation) ;

 return QuestionContent ;
}




short generateNumber(short level)
{
 switch(level)
  {
  case enQuestionLevel::easy :
   return RandomNumber(1,10) ;
  case enQuestionLevel::medium :
   return RandomNumber(11,50) ;
  case enQuestionLevel::hard :
   return RandomNumber(51,99) ;
  }
}



void generateRandomlyIfMix(stQuestionContent &questionContent)
{
 if (questionContent.inputs.InputOperation == enOperationType::Mix)
 questionContent.operation =(enOperationType) RandomNumber(1,4) ;

 if (questionContent.inputs.inputLevel == enQuestionLevel::mix)
 questionContent.level = (enQuestionLevel) RandomNumber(1,3) ;

}




short simpleCalculator(stQuestionContent questionContent)
{
 switch (questionContent.operation)
 {
 case enOperationType::add :
  return questionContent.number1 + questionContent.number2 ;
 case enOperationType::subtract :
  return questionContent.number1 - questionContent.number2 ;
 case enOperationType::multiply :
  return questionContent.number1 * questionContent.number2 ;
 case enOperationType::divide :
  return questionContent.number1 / questionContent.number2 ;
 }
}




stQuestionContent readQuestionContent(stQuestionContent &questionContent)
{
 questionContent.operation = (enOperationType) questionContent.inputs.InputOperation ;
 questionContent.level = (enQuestionLevel) questionContent.inputs.inputLevel;
 generateRandomlyIfMix(questionContent);
 //roundComponents.operation = getOperation(roundComponents.operation) ;
 questionContent.number1 = generateNumber(questionContent.level) ;
 questionContent.number2 = generateNumber(questionContent.level) ;
 questionContent.operationResult = simpleCalculator(questionContent) ;

 return questionContent ;
}




string getLevelText(short level)
{
 string levelType [4] = {"Easy","Medium","Hard","Mix"} ;
 return levelType [level - 1] ;
}


char getOpTypeSympol(short operation)
{
 char operationsType [5] = {'+' ,'-' , 'x' ,'/'};
 return operationsType [operation - 1] ;
}



void printQuestionInfo(short round,stQuestionContent questionContent)
{
 cout << endl << endl << endl
      << "Question [" << round << "/" << questionContent.inputs.questionsNumber << "]" << newLine(2)
      << questionContent.number1 << newLine(1)
      << questionContent.number2 << " "
      << getOpTypeSympol(questionContent.operation) << newLine(1)
      << "_________"
      << newLine(1) ;
}



bool isWinInGame(stGameResult gameResults)
{
 return gameResults.winTimes >= gameResults.loseTimes ;
}



bool IsWinInRound(stQuestionContent questionContent)
{
 return questionContent.operationResult == questionContent.userAnswer ;
}



void setColorOfSecreen(bool condition)
{
 if(condition)
  system("color 2F") ;
 else
  system("color 4F") ;
}



void printQuestionResult(bool Win,short result)
{
 setColorOfSecreen(Win) ;
 cout << endl ;
 if(Win)
  cout << "Right answer :)" ;
 else
 {
  cout << "\a" << "Wrong answer :( \n"
       << "The right answer is : " << result ;
 }
}




stGameResult fillGameResult(stGameResult &results,stQuestionContent questionContent)
{
 results.questionsNumber = questionContent.inputs.questionsNumber ;
 results.opType = getOpTypeSympol(questionContent.inputs.InputOperation) ;
 results.level = getLevelText(questionContent.inputs.inputLevel) ;

 return results ;
}



void emptyVariables(stGameResult &prerviousGame)
{
 /*previousInputs.questionsNumber = 0 ;
 previousInputs.inputLevel = 0 ;
 previousInputs.InputOperation = 0 ;
 questionContentuserAnswer = 0 ;*/
 prerviousGame.questionsNumber = 0 ;
 prerviousGame.level = "" ;
 prerviousGame.opType = 0 ;
 prerviousGame.winTimes = 0 ;
 prerviousGame.loseTimes = 0 ;
}




void playMathGame(stGameResult &gameResult,stQuestionContent &questionContent)
{
 questionContent = readQuestionInfo(questionContent) ;

 cout << "--------------------------------" ;

 for(short question = 1 ; question <= questionContent.inputs.questionsNumber ; question++)
 {
 readQuestionContent(questionContent) ;
 printQuestionInfo(question, questionContent) ;
 cin >> questionContent.userAnswer ;
 bool win = IsWinInRound(questionContent) ;
 printQuestionResult(win, questionContent.operationResult) ;

 if(win)
  gameResult.winTimes++ ;
 else
  gameResult.loseTimes++ ;
 }

 fillGameResult(gameResult,questionContent) ;
}

//not used
string GetFinalResultsText(bool passResult)
{
 if(passResult)
  return "Pass :)" ;
 else
  return "Fail :(" ;
}



void printTopBar(bool finalResult)
{

 string resultWord = "" ;

 if(finalResult)
  resultWord = "Pass :)" ;
 else
  resultWord = "Fail :(" ;

  cout << newLine(4)
       << "___________________________" << newLine(2)
       << " Final Result Is " << resultWord << newLine(1)
       << "___________________________"
       << newLine(1) << endl ;

  setColorOfSecreen(finalResult) ;

}





void printGameResults(stGameResult gameResults, stQuestionContent questionContent)
{
 cout << "Number of questions : " << gameResults.questionsNumber << newLine(1)
      << "Questions level     : " << gameResults.level << newLine(1) ;
 cout << "Operation Type      : " ;

   if(questionContent.inputs.InputOperation == enOperationType::Mix)
    cout << "Mix"  ;
   else
    cout << gameResults.opType ;

 cout << newLine(1)
      << "Right answers       : " << gameResults.winTimes << newLine(1)
      << "Wrong answers       : " << gameResults.loseTimes << newLine(1)
      << "___________________________"
      << newLine(1) << endl ;
}




void resetScreen()
{
 system("cls");
 system("color 0F");
}



void startGame()
{
 char YesOrNo = 'y' ;
 stQuestionContent questionContent  ;
 stGameResult gameResult ;
 do
 {
 resetScreen() ;
 emptyVariables(gameResult) ;
 playMathGame(gameResult,questionContent);
 printTopBar(isWinInGame(gameResult)) ;
 printGameResults(gameResult,questionContent) ;
 cout << "Do you want to play again Y/N ? " ;
 cin >> YesOrNo ;
 }while(YesOrNo == 'y' || YesOrNo == 'Y');
}


int main()
{
    srand((unsigned)time(NULL));

    startGame();


    return 0;
}
