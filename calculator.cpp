#include "calculator.h"

double Calculator::evaluate(double num1, double num2, char op, bool &hasError, std::string &errorMsg) {
    hasError = false;
    errorMsg = "";

    switch (op) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            if (num2 == 0.0) {
                hasError = true;
                errorMsg = "Error: Div by 0";
                return 0.0;
            }
            return num1 / num2;
        default:
            hasError = true;
            errorMsg = "Error: Invalid Op";
            return 0.0;
    }
}