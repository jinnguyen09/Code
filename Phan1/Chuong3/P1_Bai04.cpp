#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <map>
#include <cmath>
#include <stdexcept>
using namespace std;

double calculate(double a, double b, string op) {
    if (op == "+")
        return a + b;

    if (op == "-")
        return a - b;

    if (op == "*")
        return a * b;

    if (op == "/") {
        if (b == 0) {
            throw runtime_error("Khong the chia cho 0!");
        }

        return a / b;
    }

    if (op == "^")
        return pow(a, b);

    throw invalid_argument("Toan tu khong hop le!");
}

double evaluatePostfix(
    string expr,
    const map<string, double>& values
) {
    stack<double> s;
    stringstream ss(expr);
    string token;

    while (ss >> token) {

        if (values.count(token)) {
            s.push(values.at(token));
        }

        else if (token == "+" || token == "-" ||
                 token == "*" || token == "/" ||
                 token == "^") {

            if (s.size() < 2) {
                throw invalid_argument("Thieu toan hang!");
            }

            double b = s.top();
            s.pop();

            double a = s.top();
            s.pop();

            double result = calculate(a, b, token);
            s.push(result);
        }

        else {
            size_t pos;
            double number = stod(token, &pos);

            if (pos != token.length()) {
                throw invalid_argument("Toan hang khong hop le!");
            }

            s.push(number);
        }
    }

    if (s.size() != 1) {
        throw invalid_argument("Bieu thuc khong hop le!");
    }

    return s.top();
}

int main() {
    string expr = "A B + C *";

    map<string, double> values = {
        {"A", 3},
        {"B", 5},
        {"C", 2}
    };

    cout << "Bieu thuc hau to: " << expr << endl;
    cout << "A = 3, B = 5, C = 2" << endl;

    cout << "Ket qua: "
         << evaluatePostfix(expr, values) << endl;

    return 0;
}
