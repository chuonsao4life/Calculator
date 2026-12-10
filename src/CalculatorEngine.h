#pragma once

#include <string>

class CalculatorEngine {
public:
    enum class Operator {
        None,
        Add,
        Subtract,
        Multiply,
        Divide
    };

    CalculatorEngine();

    void inputDigit(char digit);
    void inputDecimal();
    void setOperator(Operator op);
    void evaluate();
    void clearAll();
    void clearEntry();
    void backspace();
    void toggleSign();
    void applyPercent();

    const std::string& displayText() const noexcept;
    const std::string& expressionText() const noexcept;
    bool hasError() const noexcept;

    static std::string operatorSymbol(Operator op);

private:
    double currentValue() const;
    bool compute(double lhs, double rhs, Operator op, double& result) const;
    static std::string formatNumber(double value);
    void setError(const std::string& expression);

    std::string currentInput_;
    std::string expressionText_;
    double accumulator_;
    Operator pendingOp_;
    double lastOperand_;
    Operator lastOp_;
    bool waitingForOperand_;
    bool justEvaluated_;
    bool errorState_;
};
