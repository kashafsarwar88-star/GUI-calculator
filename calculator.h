#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>

class Calculator {
public:
    static double evaluate(double num1, double num2, char op, bool &hasError, std::string &errorMsg);
};

#endif // CALCULATOR_H