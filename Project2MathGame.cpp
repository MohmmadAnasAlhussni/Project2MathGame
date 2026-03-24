#include<iostream>
#include<cstdlib>
using namespace std; 
enum enQuestionLevel{Easy = 1, Mid =2 , Hard = 3, Mix = 4}; 
enum enOperationType{Add = 1 , Sub =2 , Mul = 3 , Div = 4 , MixOp = 5}; 
struct stQuestion
{
	int Number1 = 0; 
	int Number2 = 0;
	enOperationType OperationType; 
	enQuestionLevel QuestionLevel; 
	int PlayerAnswer = 0; 
	int CorrectAnswer = 0; 
	bool AnswerResult = false; 
};
struct stQuiz
{
	stQuestion QuestionList[100]; 
	short NumberOfQuestions = 0; 
	short NumberOfRightAnswer = 0; 
	short NumberOfWrongAnswer = 0;
	enOperationType OperationType;
	enQuestionLevel QuestionLevel;
	bool isPass = false; 
};
void ResetScreen() {
	system("cls"); 
	system("color 0F"); 
}
short ReadHowManyQuestion() {
	short NumberOfQuestion = 0; 
	do {
		cout << "How Many Question Do you Want Answer ?"; 
		cin >> NumberOfQuestion; 
	} while (NumberOfQuestion < 1 || NumberOfQuestion > 10); 
	return NumberOfQuestion; 
}
enQuestionLevel ReadQuestionLevel() {
	short QuestionLevel = 0; 
	do {
		cout << "Enter Question Level Do you want Easy[1] , Mid[2] , Hard[3] , Mix[4] ?";
		cin >> QuestionLevel;
	} while (QuestionLevel < 1 || QuestionLevel > 4);
	return (enQuestionLevel)QuestionLevel; 
}
enOperationType ReadOperationType() {
	short OperationType = 0;
	do {
		cout << "Enter Question Operation Do you want Add[1] , Sub[2] , Mul[3] , Div[4] , Mix[5] ?";
		cin >> OperationType;
	} while (OperationType < 1 || OperationType > 5);
	return (enOperationType)OperationType;
}
short RandomNumber(int From, int To) {
	return rand() % (To - From + 1) + From; 
}
int SimpleCalculator(int Number1, int Number2, enOperationType OperationType) {
	switch (OperationType)
	{
	case Add:
		return Number1 + Number2; 
	case Sub:
		return Number1 - Number2;
	case Mul:
		return Number1 * Number2;
	case Div:
		return Number1 / Number2;
	default:
		return Number1 + Number2;
	}
}
stQuestion GenerateQuestion(enQuestionLevel QuestionLevel , enOperationType OperationType) {
	stQuestion Question; 
	if (QuestionLevel == enQuestionLevel::Mix) {
		QuestionLevel =(enQuestionLevel) RandomNumber(1,3);
	}
	if (OperationType == enOperationType::MixOp) {
		OperationType = (enOperationType)RandomNumber(1, 4);
	}
	Question.OperationType = OperationType; 
	switch (QuestionLevel)
	{
	case Easy:
		Question.Number1 = RandomNumber(1, 10); 
		Question.Number2 = RandomNumber(1, 10);
		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType); 
		Question.QuestionLevel = QuestionLevel; 
		return Question; 
	case Mid:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);
		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = QuestionLevel;
		return Question;
	case Hard:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);
		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = QuestionLevel;
		return Question;
	}
}
void GenerateQuizQuestions(stQuiz& Quiz) {
	for (short Question = 0; Question < Quiz.NumberOfQuestions; Question++)
	{
		Quiz.QuestionList[Question] = GenerateQuestion(Quiz.QuestionLevel, Quiz.OperationType); 
	}
}
string GetOpTypeSymbol(enOperationType OperationType) {
	switch (OperationType)
	{
	case Add:
		return "+";
	case Sub:
		return "-";
	case Mul:
		return "*";
	case Div:
		return "/";

	default:

		return "Mix";
	}
}
void PrintTheQuestion(stQuiz& Quiz, short QuestionNumber)
{
	cout << "\n";
	cout << "Question [" << QuestionNumber + 1 << "/" << Quiz.NumberOfQuestions << "] \n\n";
	cout << Quiz.QuestionList[QuestionNumber].Number1 << endl;
	cout << Quiz.QuestionList[QuestionNumber].Number2 << " ";
	cout << GetOpTypeSymbol(Quiz.QuestionList[QuestionNumber].OperationType);
	cout << "\n_________" << endl;
}
int ReadQuestionAnswer() {
	int Answer = 0; 
	cin >> Answer; 
	return Answer; 
}
void SetScreenColor(bool AnswerResult)
{
	if (AnswerResult)
		system("color 2F"); // Green for correct answers.
	else
	{
		system("color 4F"); // Red for incorrect answers.
		cout << "\a";       // Plays an alert sound.
	}
}
void CorrectTheQuestionAnswer(stQuiz& Quiz , short QuestionNumber) {
	if (Quiz.QuestionList[QuestionNumber].PlayerAnswer != Quiz.QuestionList[QuestionNumber].CorrectAnswer) {
		Quiz.QuestionList[QuestionNumber].AnswerResult = false;
		Quiz.NumberOfWrongAnswer++;
		cout << "Wrong Answer :-(\n";
		cout << "The right answer is : ";
		cout << Quiz.QuestionList[QuestionNumber].CorrectAnswer;
		cout << "\n";

	}
	else {
		Quiz.QuestionList[QuestionNumber].AnswerResult = true;
		Quiz.NumberOfRightAnswer++;
		cout << "Right Answer :-)\n";
		cout << "\n";
	}
	cout << endl;
	SetScreenColor(Quiz.QuestionList[QuestionNumber].AnswerResult); 
}
void AskAndCorrectQuestionListAnswers(stQuiz& Quiz) {
	for (short QuestionNumber = 0; QuestionNumber < Quiz.NumberOfQuestions; QuestionNumber++)
	{
		PrintTheQuestion(Quiz, QuestionNumber); 
		Quiz.QuestionList[QuestionNumber].PlayerAnswer = ReadQuestionAnswer(); 
		CorrectTheQuestionAnswer(Quiz , QuestionNumber); 
	}
	Quiz.isPass = (Quiz.NumberOfRightAnswer >= Quiz.NumberOfWrongAnswer); 
}
string GetFinalResultsText(bool isPass)
{
	if (isPass)
		return "PASS :-)";
	else
		return "Fail :-(";
}
string QuestionLevelText(enQuestionLevel QuestionsLevel)
{
	string arrQuestionLevelText[4] = { "Easy", "Med", "Hard", "Mix" };
	return arrQuestionLevelText[QuestionsLevel - 1];
}
void PrintQuizResults(stQuiz Quiz) {
	cout << "_______________________\n";
	cout << "       Final Result is " << GetFinalResultsText(Quiz.isPass) << "\n";
	cout << "_______________________\n";
	cout << "Number Question        " << Quiz.NumberOfQuestions << "\n";
	cout << "Question Level         " << QuestionLevelText(Quiz.QuestionLevel) << "\n";
	cout << "OpType                 " << GetOpTypeSymbol(Quiz.OperationType) << "\n";
	cout << "Number Of Right Answer " << Quiz.NumberOfRightAnswer << "\n";
	cout << "Number Of Wrong Answer " << Quiz.NumberOfWrongAnswer << "\n";
	cout << "_______________________\n";
}
void PlayGame() {
	stQuiz Quiz; 
	Quiz.NumberOfQuestions = ReadHowManyQuestion();
	Quiz.QuestionLevel = ReadQuestionLevel(); 
	Quiz.OperationType = ReadOperationType(); 
	GenerateQuizQuestions(Quiz); 
	AskAndCorrectQuestionListAnswers(Quiz); 
	PrintQuizResults(Quiz); 
}
void StartMathGame() {
	char PlayAgain = 'y'; 
	do {
		ResetScreen(); 
		PlayGame(); 
		cout << "Do you Want to Play Again y/n?"; 
		cin >> PlayAgain; 
	} while (PlayAgain == 'y' || PlayAgain == 'Y'); 
}
int main() {
	srand((unsigned)time(NULL)); 
	StartMathGame(); 
}