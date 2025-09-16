#include "functions.h"

#include <limits>
#include <cctype>
#include <unordered_map>
#include <map>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>

// 1) Minimum of numbers
int min(const std::vector<int>& vec) {
    if (vec.empty()) {
        return std::numeric_limits<int>::min();
    }
    int m = vec[0];
    for (int v : vec) {
        if (v < m) m = v;
    }
    return m;
}

// 2) Digit conversion
std::string convertDigits(int digit) {
    static const char* words[10] = {
        "zero","one","two","three","four",
        "five","six","seven","eight","nine"
    };
    if (digit >= 0 && digit <= 9) return words[digit];
    return "error";
}

// 3) Calculator
double calculator(double operand1, char operation, double operand2) {
    switch (operation) {
        case '+': return operand1 + operand2;
        case '-': return operand1 - operand2;
        case '*': return operand1 * operand2;
        case '/': return operand2 == 0.0 ? std::numeric_limits<double>::infinity()
                                         : operand1 / operand2;
        default:  return 0.0; // per spec: no validation; undefined op not checked
    }
}

// 4) Word Counter (single spaces, no leading/trailing)
int countWords(const std::string& s) {
    if (s.empty()) return 0;
    // Words separated by a single space; no leading/trailing spaces.
    // Count spaces + 1.
    int spaces = 0;
    for (char c : s) if (c == ' ') ++spaces;
    return spaces + 1;
}

// 5) Palindrome Checker (case-insensitive, no spaces/punct in input)
bool isPalindrome(const std::string& s) {
    if (s.empty()) return true;
    std::size_t i = 0, j = s.size() - 1;
    while (i < j) {
        char a = static_cast<char>(std::tolower(static_cast<unsigned char>(s[i])));
        char b = static_cast<char>(std::tolower(static_cast<unsigned char>(s[j])));
        if (a != b) return false;
        ++i; --j;
    }
    return true;
}

// 6) Reverse list in place
void reverseList(std::vector<int>& vec) {
    std::size_t i = 0, j = vec.size();
    if (j == 0) return;
    --j;
    while (i < j) {
        std::swap(vec[i], vec[j]);
        ++i; --j;
    }
}

// 7) Sentence Capitalization (capitalize first letter of each word)
void capitalizeSentence(std::string& sentence) {
    if (sentence.empty()) return;
    // Capitalize first char if alphabetic
    if (std::isalpha(static_cast<unsigned char>(sentence[0]))) {
        sentence[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(sentence[0])));
    }
    // After any single space, capitalize next alphabetic char
    for (std::size_t i = 1; i < sentence.size(); ++i) {
        if (sentence[i - 1] == ' ' && std::isalpha(static_cast<unsigned char>(sentence[i]))) {
            sentence[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(sentence[i])));
        }
    }
}

// 8) String Splitter
std::vector<std::string> splitString(const std::string& s, char delimiter) {
    std::vector<std::string> parts;
    if (s.empty()) return parts; // empty vector if input empty
    std::string current;
    for (char c : s) {
        if (c == delimiter) {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(c);
        }
    }
    parts.push_back(current); // last segment (possibly empty)
    return parts;
}

// Helper for #9: lowercased copy
static std::string toLowerCopy(const std::string& in) {
    std::string out;
    out.reserve(in.size());
    for (unsigned char c : in) out.push_back(static_cast<char>(std::tolower(c)));
    return out;
}

// 9) Unique Words (ignore punctuation, case-insensitive, words separated by single spaces)
std::vector<std::string> uniqueWords(const std::string& s) {
    // We will parse characters: build tokens of [A-Za-z0-9], treat other chars as separators.
    std::unordered_map<std::string, bool> seen;
    std::vector<std::string> order; // preserve first-seen order

    std::string token;
    token.reserve(s.size());
    for (unsigned char ch : s) {
        if (std::isalnum(ch)) {
            token.push_back(static_cast<char>(std::tolower(ch)));
        } else if (ch == ' ' || std::ispunct(ch)) {
            if (!token.empty()) {
                if (!seen.count(token)) {
                    seen[token] = true;
                    order.push_back(token);
                }
                token.clear();
            }
        } else {
            // any other whitespace not expected per spec; treat as separator
            if (!token.empty()) {
                if (!seen.count(token)) {
                    seen[token] = true;
                    order.push_back(token);
                }
                token.clear();
            }
        }
    }
    if (!token.empty()) {
        if (!seen.count(token)) {
            seen[token] = true;
            order.push_back(token);
        }
    }
    return order;
}

// 10) Mode (tie -> smallest number)
int mode(const std::vector<int>& vec) {
    std::unordered_map<int, int> freq;
    int bestVal = 0;
    int bestCnt = -1;
    bool first = true;
    for (int v : vec) {
        int c = ++freq[v];
        if (first || c > bestCnt || (c == bestCnt && v < bestVal)) {
            bestCnt = c;
            bestVal = v;
            first = false;
        }
    }
    return bestVal;
}

// 11) Craps
// diceRolls = [d1, d2, d1, d2, ...]; each 1..6; return 0=player, 1=house, 2=need more, -1=invalid input
int playCraps(const std::vector<int>& diceRolls) {
    // Validate inputs first
    for (int d : diceRolls) {
        if (d < 1 || d > 6) return -1;
    }
    if (diceRolls.size() < 2) return 2;

    // Helper to get sum of pair at index 2*k and 2*k+1
    auto pair_sum = [&](std::size_t k, int& sumOut) -> bool {
        std::size_t i = 2 * k;
        if (i + 1 >= diceRolls.size()) return false;
        sumOut = diceRolls[i] + diceRolls[i + 1];
        return true;
    };

    int sum = 0;
    if (!pair_sum(0, sum)) return 2;

    // First roll outcomes
    if (sum == 7 || sum == 11) return 0;              // player wins
    if (sum == 2 || sum == 3 || sum == 12) return 1;  // house wins

    // Point is established
    int point = sum;
    std::size_t k = 1;
    while (true) {
        int s = 0;
        if (!pair_sum(k, s)) return 2; // need more rolls
        if (s == point) return 0;      // player wins
        if (s == 7) return 1;          // house wins
        ++k;
    }
}

// 12) Print polynomials
// Coeff order: highest degree -> ... -> constant (matches the provided example)
void printPoly(const std::vector<double>& coeffs) {
    std::ostringstream out;
    out << "P(x) = ";

    int n = static_cast<int>(coeffs.size());
    int deg = n - 1;

    bool printedAny = false;
    for (int i = 0; i < n; ++i) {
        double c = coeffs[i];
        int power = deg - i;
        if (c == 0.0) continue;

        if (printedAny) out << " + ";
        out << "(" << c << ")";
        if (power > 1) {
            out << "*x^" << power;
        } else if (power == 1) {
            out << "*x";
        } else {
            // power == 0 : constant term, nothing added
        }
        printedAny = true;
    }

    if (!printedAny) {
        out << "0";
    }

    std::cout << out.str();
}

// 13) Evaluate polynomials
// Same ordering assumption as printPoly: coeffs[0] * x^deg + ... + coeffs[last] * x^0
double evalPoly(const std::vector<double>& coeffs, double x) {
    // Use Horner's method consistent with highest->lowest ordering
    if (coeffs.empty()) return 0.0;
    double acc = 0.0;
    for (double c : coeffs) {
        acc = acc * x + c;
    }
    return acc;
}
