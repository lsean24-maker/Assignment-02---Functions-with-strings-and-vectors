#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <vector>
#include <string>

// 1) Minimum of numbers
int min(const std::vector<int>& vec);

// 2) Digit conversion
std::string convertDigits(int digit);

// 3) Calculator
double calculator(double operand1, char operation, double operand2);

// 4) Word Counter
int countWords(const std::string& s);

// 5) Palindrome Checker
bool isPalindrome(const std::string& s);

// 6) Reversing a list in place
void reverseList(std::vector<int>& vec);

// 7) Sentence Capitalization
void capitalizeSentence(std::string& sentence);

// 8) String Splitter
std::vector<std::string> splitString(const std::string& s, char delimiter);

// 9) Unique Words
std::vector<std::string> uniqueWords(const std::string& s);

// 10) Mode
int mode(const std::vector<int>& vec);

// 11) Craps
int playCraps(const std::vector<int>& diceRolls);

// 12) Print polynomials
void printPoly(const std::vector<double>& coeffs);

// 13) Evaluate polynomials
double evalPoly(const std::vector<double>& coeffs, double x);

#endif // FUNCTIONS_H
