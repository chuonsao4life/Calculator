#include "CalculatorWindow.h"

#include <QGridLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QSizePolicy>
#include <QVBoxLayout>
#include <QWidget>

CalculatorWindow::CalculatorWindow(QWidget* parent)
    : QMainWindow(parent),
      engine_(),
      expressionLabel_(nullptr),
      displayLabel_(nullptr) {
    setWindowTitle(QStringLiteral("Calculator"));
    setMinimumSize(340, 520);
    resize(360, 560);

    setupUi();
    applyStyles();
    updateDisplay();
}

QString CalculatorWindow::displayText() const {
    return displayLabel_ ? displayLabel_->text() : QString();
}

QString CalculatorWindow::expressionText() const {
    return expressionLabel_ ? expressionLabel_->text() : QString();
}

void CalculatorWindow::keyPressEvent(QKeyEvent* event) {
    switch (event->key()) {
        case Qt::Key_0:
        case Qt::Key_1:
        case Qt::Key_2:
        case Qt::Key_3:
        case Qt::Key_4:
        case Qt::Key_5:
        case Qt::Key_6:
        case Qt::Key_7:
        case Qt::Key_8:
        case Qt::Key_9: {
            const char digit = static_cast<char>('0' + (event->key() - Qt::Key_0));
            engine_.inputDigit(digit);
            updateDisplay();
            return;
        }
        case Qt::Key_Period:
        case Qt::Key_Comma:
            engine_.inputDecimal();
            updateDisplay();
            return;
        case Qt::Key_Plus:
            engine_.setOperator(CalculatorEngine::Operator::Add);
            updateDisplay();
            return;
        case Qt::Key_Minus:
            engine_.setOperator(CalculatorEngine::Operator::Subtract);
            updateDisplay();
            return;
        case Qt::Key_Asterisk:
            engine_.setOperator(CalculatorEngine::Operator::Multiply);
            updateDisplay();
            return;
        case Qt::Key_Slash:
            engine_.setOperator(CalculatorEngine::Operator::Divide);
            updateDisplay();
            return;
        case Qt::Key_Percent:
            engine_.applyPercent();
            updateDisplay();
            return;
        case Qt::Key_Return:
        case Qt::Key_Enter:
        case Qt::Key_Equal:
            engine_.evaluate();
            updateDisplay();
            return;
        case Qt::Key_Backspace:
            engine_.backspace();
            updateDisplay();
            return;
        case Qt::Key_Escape:
            engine_.clearAll();
            updateDisplay();
            return;
        case Qt::Key_Delete:
            engine_.clearEntry();
            updateDisplay();
            return;
        default:
            QMainWindow::keyPressEvent(event);
            return;
    }
}

void CalculatorWindow::setupUi() {
    auto* central = new QWidget(this);
    central->setObjectName(QStringLiteral("centralWidget"));
    setCentralWidget(central);

    auto* mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(12);

    auto* displayContainer = new QWidget(central);
    displayContainer->setObjectName(QStringLiteral("displayContainer"));
    auto* displayLayout = new QVBoxLayout(displayContainer);
    displayLayout->setContentsMargins(14, 14, 14, 14);
    displayLayout->setSpacing(4);

    expressionLabel_ = new QLabel(displayContainer);
    expressionLabel_->setObjectName(QStringLiteral("expressionLabel"));
    expressionLabel_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    expressionLabel_->setMinimumHeight(24);
    expressionLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

    displayLabel_ = new QLabel(displayContainer);
    displayLabel_->setObjectName(QStringLiteral("displayLabel"));
    displayLabel_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    displayLabel_->setMinimumHeight(56);
    displayLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

    displayLayout->addWidget(expressionLabel_);
    displayLayout->addWidget(displayLabel_);
    mainLayout->addWidget(displayContainer);

    auto* grid = new QGridLayout();
    grid->setSpacing(8);

    // Row 0: Function keys
    auto* btnPercent = createButton(QStringLiteral("%"), QStringLiteral("btnPercent"), QStringLiteral("function"));
    auto* btnClearEntry = createButton(QStringLiteral("CE"), QStringLiteral("btnClearEntry"), QStringLiteral("function"));
    auto* btnClear = createButton(QStringLiteral("C"), QStringLiteral("btnClear"), QStringLiteral("function"));
    auto* btnBackspace = createButton(QString::fromUtf8("\u232B"), QStringLiteral("btnBackspace"), QStringLiteral("function"));

    connect(btnPercent, &QPushButton::clicked, this, [this]() {
        engine_.applyPercent();
        updateDisplay();
    });
    connect(btnClearEntry, &QPushButton::clicked, this, [this]() {
        engine_.clearEntry();
        updateDisplay();
    });
    connect(btnClear, &QPushButton::clicked, this, [this]() {
        engine_.clearAll();
        updateDisplay();
    });
    connect(btnBackspace, &QPushButton::clicked, this, [this]() {
        engine_.backspace();
        updateDisplay();
    });

    grid->addWidget(btnPercent, 0, 0);
    grid->addWidget(btnClearEntry, 0, 1);
    grid->addWidget(btnClear, 0, 2);
    grid->addWidget(btnBackspace, 0, 3);

    // Digit buttons 0-9
    auto addDigitButton = [this, grid](char digit, int row, int col) {
        const QString label = QString(QLatin1Char(digit));
        auto* btn = createButton(label, QStringLiteral("btn") + label, QStringLiteral("digit"));
        connect(btn, &QPushButton::clicked, this, [this, digit]() {
            engine_.inputDigit(digit);
            updateDisplay();
        });
        grid->addWidget(btn, row, col);
    };

    addDigitButton('7', 1, 0);
    addDigitButton('8', 1, 1);
    addDigitButton('9', 1, 2);

    addDigitButton('4', 2, 0);
    addDigitButton('5', 2, 1);
    addDigitButton('6', 2, 2);

    addDigitButton('1', 3, 0);
    addDigitButton('2', 3, 1);
    addDigitButton('3', 3, 2);

    auto* btnToggleSign = createButton(QString::fromUtf8("\u00B1"), QStringLiteral("btnToggleSign"), QStringLiteral("digit"));
    connect(btnToggleSign, &QPushButton::clicked, this, [this]() {
        engine_.toggleSign();
        updateDisplay();
    });
    grid->addWidget(btnToggleSign, 4, 0);

    addDigitButton('0', 4, 1);

    auto* btnDecimal = createButton(QStringLiteral("."), QStringLiteral("btnDecimal"), QStringLiteral("digit"));
    connect(btnDecimal, &QPushButton::clicked, this, [this]() {
        engine_.inputDecimal();
        updateDisplay();
    });
    grid->addWidget(btnDecimal, 4, 2);

    // Arithmetic operator buttons
    auto addOperatorButton = [this, grid](const QString& text,
                                          const QString& objName,
                                          CalculatorEngine::Operator op,
                                          int row) {
        auto* btn = createButton(text, objName, QStringLiteral("operator"));
        connect(btn, &QPushButton::clicked, this, [this, op]() {
            engine_.setOperator(op);
            updateDisplay();
        });
        grid->addWidget(btn, row, 3);
    };

    addOperatorButton(QString::fromUtf8("\u00F7"), QStringLiteral("btnDivide"), CalculatorEngine::Operator::Divide, 1);
    addOperatorButton(QString::fromUtf8("\u00D7"), QStringLiteral("btnMultiply"), CalculatorEngine::Operator::Multiply, 2);
    addOperatorButton(QStringLiteral("-"), QStringLiteral("btnSubtract"), CalculatorEngine::Operator::Subtract, 3);
    addOperatorButton(QStringLiteral("+"), QStringLiteral("btnAdd"), CalculatorEngine::Operator::Add, 4);

    // Row 5: Full-width Equals button
    auto* btnEquals = createButton(QStringLiteral("="), QStringLiteral("btnEquals"), QStringLiteral("equals"));
    connect(btnEquals, &QPushButton::clicked, this, [this]() {
        engine_.evaluate();
        updateDisplay();
    });
    grid->addWidget(btnEquals, 5, 0, 1, 4);

    for (int col = 0; col < 4; ++col) {
        grid->setColumnStretch(col, 1);
    }
    for (int row = 0; row < 6; ++row) {
        grid->setRowStretch(row, 1);
    }

    mainLayout->addLayout(grid, 1);
}

QPushButton* CalculatorWindow::createButton(const QString& text,
                                            const QString& objectName,
                                            const QString& role) {
    auto* button = new QPushButton(text, this);
    button->setObjectName(objectName);
    button->setProperty("role", role);
    button->setFocusPolicy(Qt::NoFocus);
    button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    button->setMinimumHeight(52);
    return button;
}

void CalculatorWindow::applyStyles() {
    setStyleSheet(QStringLiteral(R"(
        QWidget#centralWidget {
            background-color: #181a20;
        }
        QWidget#displayContainer {
            background-color: #22252e;
            border-radius: 12px;
            border: 1px solid #2f3340;
        }
        QLabel#expressionLabel {
            color: #9aa0b0;
            font-size: 14px;
            font-weight: 500;
        }
        QLabel#displayLabel {
            color: #f4f6fb;
            font-size: 36px;
            font-weight: 600;
        }
        QPushButton {
            border: none;
            border-radius: 10px;
            font-size: 20px;
            font-weight: 500;
            color: #f4f6fb;
        }
        QPushButton[role="digit"] {
            background-color: #2b2f3a;
        }
        QPushButton[role="digit"]:hover {
            background-color: #363b49;
        }
        QPushButton[role="digit"]:pressed {
            background-color: #232730;
        }
        QPushButton[role="function"] {
            background-color: #3a3f4f;
            color: #e4e8f2;
            font-size: 18px;
        }
        QPushButton[role="function"]:hover {
            background-color: #464c5f;
        }
        QPushButton[role="function"]:pressed {
            background-color: #303442;
        }
        QPushButton[role="operator"] {
            background-color: #324468;
            color: #dbe8ff;
            font-size: 22px;
        }
        QPushButton[role="operator"]:hover {
            background-color: #3d5480;
        }
        QPushButton[role="operator"]:pressed {
            background-color: #283754;
        }
        QPushButton[role="equals"] {
            background-color: #3b82f6;
            color: #ffffff;
            font-size: 24px;
            font-weight: 600;
        }
        QPushButton[role="equals"]:hover {
            background-color: #4f90f8;
        }
        QPushButton[role="equals"]:pressed {
            background-color: #2563eb;
        }
    )"));
}

void CalculatorWindow::updateDisplay() {
    const QString text = QString::fromUtf8(engine_.displayText().c_str());
    const QString expr = QString::fromUtf8(engine_.expressionText().c_str());

    expressionLabel_->setText(expr);
    displayLabel_->setText(text);

    // Dynamically adjust font size so long numbers remain readable
    int fontSize = 36;
    if (text.length() > 14) {
        fontSize = 24;
    } else if (text.length() > 10) {
        fontSize = 30;
    }

    displayLabel_->setStyleSheet(
        QStringLiteral("color: %1; font-size: %2px; font-weight: 600;")
            .arg(engine_.hasError() ? QStringLiteral("#f87171") : QStringLiteral("#f4f6fb"))
            .arg(fontSize));
}
