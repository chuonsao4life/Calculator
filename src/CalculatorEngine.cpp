#include "CalculatorEngine.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>

namespace {
constexpr std::size_t kMaxInputDigits = 16;

std::size_t countDigits(const std::string& text) {
    return static_cast<std::size_t>(std::count_if(
        text.begin(), text.end(),
        [](unsigned char ch) { return ch >= '0' && ch <= '9'; }));
}
}  // namespace

CalculatorEngine::CalculatorEngine()
    : currentInput_("0"),
      expressionText_(),
      accumulator_(0.0),
      pendingOp_(Operator::None),
      lastOperand_(0.0),
      lastOp_(Operator::None),
      waitingForOperand_(true),
      justEvaluated_(false),
      errorState_(false) {}

void CalculatorEngine::inputDigit(char digit) {
    if (digit < '0' || digit > '9') {
        return;
    }

    if (errorState_ || justEvaluated_) {
        clearAll();
    }

    if (waitingForOperand_) {
        currentInput_.assign(1, digit);
        waitingForOperand_ = false;
        return;
    }

    if (countDigits(currentInput_) >= kMaxInputDigits) {
        return;
    }

    if (currentInput_ == "0") {
        currentInput_.assign(1, digit);
    } else if (currentInput_ == "-0") {
        currentInput_ = std::string("-") + digit;
    } else {
        currentInput_.push_back(digit);
    }
}

void CalculatorEngine::inputDecimal() {
    if (errorState_ || justEvaluated_) {
        clearAll();
    }

    if (waitingForOperand_) {
        currentInput_ = "0.";
        waitingForOperand_ = false;
        return;
    }

    if (currentInput_.find('.') == std::string::npos) {
        currentInput_.push_back('.');
    }
}

void CalculatorEngine::setOperator(Operator op) {
    if (op == Operator::None || errorState_) {
        return;
    }

    if (pendingOp_ != Operator::None && !waitingForOperand_) {
        const double rhs = currentValue();
        double result = 0.0;
        if (!compute(accumulator_, rhs, pendingOp_, result)) {
            setError(formatNumber(accumulator_) + " " + operatorSymbol(pendingOp_) + " " +
                     formatNumber(rhs) + " =");
            return;
        }
        accumulator_ = result;
        currentInput_ = formatNumber(accumulator_);
    } else {
        accumulator_ = currentValue();
    }

    pendingOp_ = op;
    waitingForOperand_ = true;
    justEvaluated_ = false;
    expressionText_ = formatNumber(accumulator_) + " " + operatorSymbol(pendingOp_);
}

void CalculatorEngine::evaluate() {
    if (errorState_) {
        return;
    }

    if (pendingOp_ != Operator::None) {
        const double lhs = accumulator_;
        const double rhs = currentValue();
        const Operator op = pendingOp_;
        double result = 0.0;
        const std::string expr = formatNumber(lhs) + " " + operatorSymbol(op) + " " +
                                 formatNumber(rhs) + " =";

        if (!compute(lhs, rhs, op, result)) {
            setError(expr);
            return;
        }

        expressionText_ = expr;
        accumulator_ = result;
        lastOperand_ = rhs;
        lastOp_ = op;
        pendingOp_ = Operator::None;
        currentInput_ = formatNumber(result);
        waitingForOperand_ = true;
        justEvaluated_ = true;
        return;
    }

    if (justEvaluated_ && lastOp_ != Operator::None) {
        const double lhs = currentValue();
        double result = 0.0;
        const std::string expr = formatNumber(lhs) + " " + operatorSymbol(lastOp_) + " " +
                                 formatNumber(lastOperand_) + " =";

        if (!compute(lhs, lastOperand_, lastOp_, result)) {
            setError(expr);
            return;
        }

        expressionText_ = expr;
        accumulator_ = result;
        currentInput_ = formatNumber(result);
        waitingForOperand_ = true;
        justEvaluated_ = true;
        return;
    }

    const double val = currentValue();
    currentInput_ = formatNumber(val);
    expressionText_ = currentInput_ + " =";
    waitingForOperand_ = true;
    justEvaluated_ = true;
}

void CalculatorEngine::clearAll() {
    currentInput_ = "0";
    expressionText_.clear();
    accumulator_ = 0.0;
    pendingOp_ = Operator::None;
    lastOperand_ = 0.0;
    lastOp_ = Operator::None;
    waitingForOperand_ = true;
    justEvaluated_ = false;
    errorState_ = false;
}

void CalculatorEngine::clearEntry() {
    if (errorState_ || justEvaluated_) {
        clearAll();
        return;
    }

    currentInput_ = "0";
    waitingForOperand_ = true;
}

void CalculatorEngine::backspace() {
    if (errorState_) {
        clearAll();
        return;
    }

    if (justEvaluated_) {
        expressionText_.clear();
        return;
    }

    if (waitingForOperand_) {
        return;
    }

    if (!currentInput_.empty()) {
        currentInput_.pop_back();
    }

    if (currentInput_.empty() || currentInput_ == "-" || currentInput_ == "-0") {
        currentInput_ = "0";
        waitingForOperand_ = true;
    }
}

void CalculatorEngine::toggleSign() {
    if (errorState_) {
        return;
    }

    if (justEvaluated_) {
        expressionText_.clear();
        justEvaluated_ = false;
    }

    if (currentValue() == 0.0 && currentInput_.find('.') == std::string::npos) {
        currentInput_ = "0";
        return;
    }

    if (!currentInput_.empty() && currentInput_[0] == '-') {
        currentInput_.erase(0, 1);
    } else {
        currentInput_.insert(0, 1, '-');
    }

    waitingForOperand_ = false;
}

void CalculatorEngine::applyPercent() {
    if (errorState_) {
        return;
    }

    const double current = currentValue();
    double percentValue = 0.0;

    if (pendingOp_ == Operator::Add || pendingOp_ == Operator::Subtract) {
        percentValue = accumulator_ * (current / 100.0);
    } else {
        percentValue = current / 100.0;
    }

    if (!std::isfinite(percentValue)) {
        setError("");
        return;
    }

    currentInput_ = formatNumber(percentValue);
    if (justEvaluated_) {
        expressionText_.clear();
        justEvaluated_ = false;
    }
    waitingForOperand_ = false;
}

const std::string& CalculatorEngine::displayText() const noexcept {
    return currentInput_;
}

const std::string& CalculatorEngine::expressionText() const noexcept {
    return expressionText_;
}

bool CalculatorEngine::hasError() const noexcept {
    return errorState_;
}

std::string CalculatorEngine::operatorSymbol(Operator op) {
    switch (op) {
        case Operator::Add:
            return "+";
        case Operator::Subtract:
            return "-";
        case Operator::Multiply:
            return "\u00D7";  // ×
        case Operator::Divide:
            return "\u00F7";  // ÷
        case Operator::None:
        default:
            return "";
    }
}

double CalculatorEngine::currentValue() const {
    if (errorState_) {
        return 0.0;
    }
    std::istringstream iss(currentInput_);
    iss.imbue(std::locale::classic());
    double value = 0.0;
    iss >> value;
    return value;
}

bool CalculatorEngine::compute(double lhs, double rhs, Operator op, double& result) const {
    switch (op) {
        case Operator::Add:
            result = lhs + rhs;
            break;
        case Operator::Subtract:
            result = lhs - rhs;
            break;
        case Operator::Multiply:
            result = lhs * rhs;
            break;
        case Operator::Divide:
            if (rhs == 0.0) {
                return false;
            }
            result = lhs / rhs;
            break;
        case Operator::None:
        default:
            result = rhs;
            break;
    }

    return std::isfinite(result);
}

std::string CalculatorEngine::formatNumber(double value) {
    if (std::abs(value) == 0.0) {
        value = 0.0;
    }

    std::ostringstream oss;
    oss.imbue(std::locale::classic());
    oss << std::setprecision(12) << value;
    return oss.str();
}

void CalculatorEngine::setError(const std::string& expression) {
    currentInput_ = "Error";
    expressionText_ = expression;
    accumulator_ = 0.0;
    pendingOp_ = Operator::None;
    lastOperand_ = 0.0;
    lastOp_ = Operator::None;
    waitingForOperand_ = true;
    justEvaluated_ = false;
    errorState_ = true;
}
