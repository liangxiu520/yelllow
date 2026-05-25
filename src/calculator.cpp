#include "calculator.hpp"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <limits>

Calculator::Calculator()
    : currentValue_("0")
    , expression_("")
    , pendingOperation_(Operation::None)
    , firstOperand_(0.0)
    , isNewInput_(true)
    , error_(false) {
}

void Calculator::clear() {
    currentValue_ = "0";
    expression_ = "";
    pendingOperation_ = Operation::None;
    firstOperand_ = 0.0;
    isNewInput_ = true;
    error_ = false;
}

void Calculator::clearEntry() {
    currentValue_ = "0";
    isNewInput_ = true;
    error_ = false;
}

void Calculator::backspace() {
    if (error_) {
        clear();
        return;
    }
    if (currentValue_.length() > 1) {
        currentValue_.pop_back();
    } else {
        currentValue_ = "0";
    }
    isNewInput_ = false;
}

void Calculator::appendDigit(char digit) {
    if (error_) {
        clear();
    }
    if (isNewInput_ || currentValue_ == "0") {
        currentValue_ = "";
        isNewInput_ = false;
    }
    if (currentValue_.length() < 15) {
        currentValue_ += digit;
    }
}

void Calculator::appendDecimal() {
    if (error_) {
        clear();
    }
    if (isNewInput_) {
        currentValue_ = "0";
        isNewInput_ = false;
    }
    if (currentValue_.find('.') == std::string::npos) {
        currentValue_ += ".";
    }
}

void Calculator::setOperation(Operation op) {
    if (error_) return;

    if (isOperationPending()) {
        calculate();
    }

    double value = std::stod(currentValue_);
    firstOperand_ = value;
    pendingOperation_ = op;
    updateExpression();
    isNewInput_ = true;
}

void Calculator::calculate() {
    if (error_ || pendingOperation_ == Operation::None) return;

    double secondOperand = std::stod(currentValue_);
    double result = evaluateOperation(firstOperand_, secondOperand, pendingOperation_);

    if (std::isnan(result) || std::isinf(result)) {
        error_ = true;
        currentValue_ = "Error";
        expression_ = "";
        pendingOperation_ = Operation::None;
        return;
    }

    currentValue_ = formatNumber(result);
    expression_ = currentValue_;
    pendingOperation_ = Operation::None;
    isNewInput_ = true;
}

void Calculator::toggleSign() {
    if (error_ || currentValue_ == "0") return;
    if (currentValue_.front() == '-') {
        currentValue_ = currentValue_.substr(1);
    } else {
        currentValue_ = "-" + currentValue_;
    }
}

void Calculator::percentage() {
    if (error_) return;
    double value = std::stod(currentValue_);
    value = value / 100.0;
    if (isOperationPending()) {
        value = firstOperand_ * value;
    }
    currentValue_ = formatNumber(value);
    isNewInput_ = true;
}

void Calculator::square() {
    if (error_) return;
    double value = std::stod(currentValue_);
    currentValue_ = formatNumber(value * value);
    isNewInput_ = true;
}

void Calculator::squareRoot() {
    if (error_) return;
    double value = std::stod(currentValue_);
    if (value >= 0) {
        currentValue_ = formatNumber(std::sqrt(value));
        isNewInput_ = true;
    }
}

void Calculator::inverse() {
    if (error_) return;
    double value = std::stod(currentValue_);
    if (value != 0) {
        currentValue_ = formatNumber(1.0 / value);
        isNewInput_ = true;
    }
}

std::string Calculator::display() const {
    if (error_) return currentValue_;
    return currentValue_;
}

std::string Calculator::getExpression() const {
    return expression_;
}

bool Calculator::isOperationPending() const {
    return pendingOperation_ != Operation::None;
}

double Calculator::evaluateOperation(double a, double b, Operation op) const {
    switch (op) {
        case Operation::Add:
            return a + b;
        case Operation::Subtract:
            return a - b;
        case Operation::Multiply:
            return a * b;
        case Operation::Divide:
            if (b == 0.0) return std::nan("");
            return a / b;
        default:
            return b;
    }
}

void Calculator::updateExpression() {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(6) << firstOperand_;
    std::string firstStr = oss.str();

    size_t dotPos = firstStr.find('.');
    if (dotPos != std::string::npos) {
        size_t lastNonZero = firstStr.find_last_not_of('0');
        if (lastNonZero != std::string::npos && lastNonZero > dotPos) {
            firstStr = firstStr.substr(0, lastNonZero + 1);
        } else {
            firstStr = firstStr.substr(0, dotPos);
        }
    }

    std::string opStr;
    switch (pendingOperation_) {
        case Operation::Add: opStr = " + "; break;
        case Operation::Subtract: opStr = " - "; break;
        case Operation::Multiply: opStr = " * "; break;
        case Operation::Divide: opStr = " / "; break;
        default: opStr = " "; break;
    }

    expression_ = firstStr + opStr;
}

std::string formatNumber(double value) {
    if (value == std::floor(value) && value < 1e10 && value > -1e10) {
        return std::to_string(static_cast<long long>(value));
    }

    std::ostringstream oss;
    oss << std::setprecision(10) << value;
    std::string result = oss.str();

    if (result.find('.') != std::string::npos) {
        size_t lastNonZero = result.find_last_not_of('0');
        if (lastNonZero != std::string::npos && lastNonZero > result.find('.')) {
            result = result.substr(0, lastNonZero + 1);
        } else if (lastNonZero == result.find('.')) {
            result = result.substr(0, lastNonZero);
        }
    }

    return result;
}