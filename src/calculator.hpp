#pragma once
#include <string>
#include <vector>
#include <functional>

enum class Operation {
    None,
    Add,
    Subtract,
    Multiply,
    Divide
};

class Calculator {
public:
    Calculator();

    void clear();
    void clearEntry();
    void backspace();
    void appendDigit(char digit);
    void appendDecimal();
    void setOperation(Operation op);
    void calculate();
    void toggleSign();
    void percentage();
    void square();
    void squareRoot();
    void inverse();

    std::string display() const;
    std::string getExpression() const;
    bool hasError() const { return error_; }

private:
    double evaluateOperation(double a, double b, Operation op) const;
    bool isOperationPending() const;
    void updateExpression();

    std::string currentValue_;
    std::string expression_;
    Operation pendingOperation_;
    double firstOperand_;
    bool isNewInput_;
    bool error_;
};

std::string formatNumber(double value);