#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <cmath>

using namespace ftxui;

class Calculator {
public:
    Calculator() : display_("0"), expression_(""), pendingOp_(0), firstOperand_(0), isNewInput_(true) {}

    void clear() {
        display_ = "0";
        expression_ = "";
        pendingOp_ = 0;
        firstOperand_ = 0;
        isNewInput_ = true;
    }

    void appendDigit(char c) {
        if (isNewInput_) {
            display_ = std::string(1, c);
            isNewInput_ = false;
        } else {
            display_ += c;
        }
    }

    void appendDecimal() {
        if (isNewInput_) {
            display_ = "0.";
            isNewInput_ = false;
        } else if (display_.find('.') == std::string::npos) {
            display_ += ".";
        }
    }

    void setOperation(int op) {
        if (pendingOp_ != 0) {
            calculate();
        }
        try {
            firstOperand_ = std::stod(display_);
        } catch (...) {
            firstOperand_ = 0;
        }
        pendingOp_ = op;
        expression_ = display_ + " " + opToString(op) + " ";
        isNewInput_ = true;
    }

    void calculate() {
        if (pendingOp_ == 0) return;
        double secondOperand = 0;
        try {
            secondOperand = std::stod(display_);
        } catch (...) {
            display_ = "Error";
            return;
        }
        
        double result = 0;
        switch (pendingOp_) {
            case 1: result = firstOperand_ + secondOperand; break;
            case 2: result = firstOperand_ - secondOperand; break;
            case 3: result = firstOperand_ * secondOperand; break;
            case 4: 
                if (secondOperand != 0) result = firstOperand_ / secondOperand;
                else { display_ = "Error"; return; }
                break;
        }
        
        display_ = std::to_string(result);
        expression_ = display_;
        pendingOp_ = 0;
        isNewInput_ = true;
    }

    void backspace() {
        if (display_.size() > 1 && display_ != "Error") {
            display_.pop_back();
        } else {
            display_ = "0";
        }
    }

    void toggleSign() {
        if (display_.empty() || display_ == "Error") return;
        if (display_[0] == '-') {
            display_ = display_.substr(1);
        } else {
            display_ = "-" + display_;
        }
    }

    void percentage() {
        try {
            double val = std::stod(display_);
            val /= 100;
            display_ = std::to_string(val);
        } catch (...) {
            display_ = "Error";
        }
    }

    void square() {
        try {
            double val = std::stod(display_);
            display_ = std::to_string(val * val);
        } catch (...) {
            display_ = "Error";
        }
    }

    void squareRoot() {
        try {
            double val = std::stod(display_);
            if (val >= 0) {
                display_ = std::to_string(std::sqrt(val));
            } else {
                display_ = "Error";
            }
        } catch (...) {
            display_ = "Error";
        }
    }

    void inverse() {
        try {
            double val = std::stod(display_);
            if (val != 0) {
                display_ = std::to_string(1 / val);
            } else {
                display_ = "Error";
            }
        } catch (...) {
            display_ = "Error";
        }
    }

    const std::string& display() const { return display_; }
    const std::string& expression() const { return expression_; }

private:
    std::string opToString(int op) {
        switch (op) {
            case 1: return "+";
            case 2: return "-";
            case 3: return "*";
            case 4: return "/";
            default: return "";
        }
    }

    std::string display_;
    std::string expression_;
    int pendingOp_;
    double firstOperand_;
    bool isNewInput_;
};

int main() {
    Calculator calc;
    auto screen = ScreenInteractive::FitComponent();

    auto btn0 = Button("0", [&] { calc.appendDigit('0'); });
    auto btn1 = Button("1", [&] { calc.appendDigit('1'); });
    auto btn2 = Button("2", [&] { calc.appendDigit('2'); });
    auto btn3 = Button("3", [&] { calc.appendDigit('3'); });
    auto btn4 = Button("4", [&] { calc.appendDigit('4'); });
    auto btn5 = Button("5", [&] { calc.appendDigit('5'); });
    auto btn6 = Button("6", [&] { calc.appendDigit('6'); });
    auto btn7 = Button("7", [&] { calc.appendDigit('7'); });
    auto btn8 = Button("8", [&] { calc.appendDigit('8'); });
    auto btn9 = Button("9", [&] { calc.appendDigit('9'); });
    auto btnDot = Button(".", [&] { calc.appendDecimal(); });
    auto btnAdd = Button("+", [&] { calc.setOperation(1); });
    auto btnSub = Button("-", [&] { calc.setOperation(2); });
    auto btnMul = Button("*", [&] { calc.setOperation(3); });
    auto btnDiv = Button("/", [&] { calc.setOperation(4); });
    auto btnEq = Button("=", [&] { calc.calculate(); });
    auto btnC = Button("C", [&] { calc.clear(); });
    auto btnCE = Button("CE", [&] { calc.clear(); });
    auto btnDel = Button("DEL", [&] { calc.backspace(); });
    auto btnPct = Button("%", [&] { calc.percentage(); });
    auto btnSign = Button("+/-", [&] { calc.toggleSign(); });
    auto btnSqrt = Button("sqrt", [&] { calc.squareRoot(); });
    auto btnSq = Button("x2", [&] { calc.square(); });
    auto btnInv = Button("1/x", [&] { calc.inverse(); });

    auto row1 = Container::Horizontal({btnPct, btnCE, btnC, btnDel});
    auto row2 = Container::Horizontal({btnInv, btnSq, btnSqrt, btnDiv});
    auto row3 = Container::Horizontal({btn7, btn8, btn9, btnMul});
    auto row4 = Container::Horizontal({btn4, btn5, btn6, btnSub});
    auto row5 = Container::Horizontal({btn1, btn2, btn3, btnAdd});
    auto row6 = Container::Horizontal({btnSign, btn0, btnDot, btnEq});

    auto container = Container::Vertical({
        row1, row2, row3, row4, row5, row6
    });

    auto component = Renderer(container, [&] {
        return vbox({
            text("Calculator") | bold | center,
            separator(),
            text(calc.expression()) | dim | right,
            text(calc.display()) | bold | right,
            separator(),
            row1->Render(),
            row2->Render(),
            row3->Render(),
            row4->Render(),
            row5->Render(),
            row6->Render(),
        }) | border;
    });

    screen.Loop(component);
    return 0;
}