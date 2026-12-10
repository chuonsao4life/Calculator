#pragma once

#include <QMainWindow>
#include <QString>

#include "CalculatorEngine.h"

class QKeyEvent;
class QLabel;
class QPushButton;

class CalculatorWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit CalculatorWindow(QWidget* parent = nullptr);

    QString displayText() const;
    QString expressionText() const;

protected:
    void keyPressEvent(QKeyEvent* event) override;

private:
    void setupUi();
    void applyStyles();
    void updateDisplay();
    QPushButton* createButton(const QString& text,
                              const QString& objectName,
                              const QString& role);

    CalculatorEngine engine_;
    QLabel* expressionLabel_;
    QLabel* displayLabel_;
};
