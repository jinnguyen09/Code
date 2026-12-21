#include <iostream>
#include <stack>
#include <string>
#include <cctype>
#include <stdexcept>
using namespace std;

int precedence(char op) {
    if (op == '^')
        return 3;

    if (op == '*' || op == '/')
        return 2;

    if (op == '+' || op == '-')
        return 1;

    return 0;
}

bool isOperator(char c) {
    return c == '+' || c == '-' ||
           c == '*' || c == '/' || c == '^';
}

string infixToPostfix(string expr) {
    stack<char> s;
    string output;

    for (size_t i = 0; i < expr.length(); i++) {
        char c = expr[i];

        if (isspace(c))
            continue;

        if (isalnum(c)) {
            while (i < expr.length() && isalnum(expr[i])) {
                output += expr[i];
                i++;
            }

            output += ' ';
            i--;
        }

        else if (c == '(') {
            s.push(c);
        }

        else if (c == ')') {
            while (!s.empty() && s.top() != '(') {
                output += s.top();
                output += ' ';
                s.pop();
            }

            if (s.empty()) {
                throw invalid_argument("Sai dau ngoac!");
            }

            s.pop();
        }

        else if (isOperator(c)) {
            while (!s.empty() && s.top() != '(' &&
                  (precedence(s.top()) > precedence(c) ||
                  (precedence(s.top()) == precedence(c)
                   && c != '^'))) {

                output += s.top();
                output += ' ';
                s.pop();
            }

            s.push(c);
        }

        else {
            throw invalid_argument("Ky tu khong hop le!");
        }
    }

    while (!s.empty()) {
        if (s.top() == '(') {
            throw invalid_argument("Sai dau ngoac!");
        }

        output += s.top();
        output += ' ';
        s.pop();
    }

    if (!output.empty()) {
        output.pop_back();
    }

    return output;
}
int main() {
    string expr = "A + B * (C - E) / (F + G)";

    cout << "Bieu thuc trung to: " << expr << endl;
    cout << "Bieu thuc hau to: "
         << infixToPostfix(expr) << endl;

    return 0;
}
