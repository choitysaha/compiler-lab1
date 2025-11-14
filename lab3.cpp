
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>
#include <cctype>
#include <sstream>

using namespace std;

// Function to check if a string is a valid identifier
bool isIdentifier(const string& token) {
    if (token.empty() || !(isalpha(token[0]) || token[0] == '_')) {
        return false;
    }
    for (char c : token) {
        if (!(isalnum(c) || c == '_')) {
            return false;
        }
    }
    return true;
}


// Function to check if a string is a keyword
bool isKeyword(const string& word) {
    static unordered_set<string> keywords = {"int", "float", "double", "char", "if", "else", "for", "while", "return", "void"};
    return keywords.find(word) != keywords.end();
}

// Function to check if a string is a number (constant)
bool isConstant(const string& token) {
    for (char c : token) {
        if (!isdigit(c) && c != '.') {
            return false;
        }
    }
    return true;
}


// Function to classify a token
void categorizeToken(const string& token) {
    // Check for keyword
    if (isKeyword(token)) {
        cout << token << " Keyword" << endl;
    }
    // Check for constant (integer or float)
    else if (isConstant(token)) {
        cout << token << "  Constant" << endl;
    }
    // Check for identifier
    else if (isIdentifier(token)) {
        cout << token << "  Identifier" << endl;
    }
    // Check for operator or punctuation
    else if (token == "+" || token == "-" || token == "*" || token == "/" || token == "=" ||
             token == "<" || token == ">" || token == "!" || token == "&" || token == "|" ||
             token == "%" || token == "^") {
        cout << token << "  Operator" << endl;
    }
    else if (token == ";" || token == "," || token == "." || token == "(" || token == ")" ||
             token == "{" || token == "}" || token == "[" || token == "]") {
        cout << token << " Punctuation" << endl;
    }
    else {
        cout << token << "  Unknown" << endl;
    }
}

// Function to tokenize and classify a line
void tokenizeLine(const string& line) {
    string token;
    for (size_t i = 0; i < line.length(); i++) {
        char currentChar = line[i];

        // If the current character is part of a token (letter, number, or underscore)
        if (isalnum(currentChar) || currentChar == '_') {
            token += currentChar;
        }
        // If the current character is an operator or punctuation
        else if (ispunct(currentChar)) {
            // If there's an existing token, classify it
            if (!token.empty()) {
                categorizeToken(token);
                token.clear();
            }

            // Now classify the punctuation or operator
            string punctOrOp(1, currentChar);
            categorizeToken(punctOrOp);
        }
        // If we encounter a space or a newline, finalize the current token
        else if (isspace(currentChar)) {
            if (!token.empty()) {
                categorizeToken(token);
                token.clear();
            }
        }
    }

    // If there's a token left at the end of the line, classify it
    if (!token.empty()) {
        categorizeToken(token);
    }
}

int main() {
    ifstream file("C:\\Users\\student\\Desktop\\Lab 2\\Lab.txt");
    if (!file) {
        cout << "Error" << endl;
        return 1;
    }

    string line;
    cout << "line:\n";
    while (getline(file, line)) {
        cout << line << endl;
        tokenizeLine(line);
    }

    file.close();
    return 0;
}
