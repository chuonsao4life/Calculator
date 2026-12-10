#include <QtTest/QtTest>
#include <QPushButton>

#include "CalculatorEngine.h"
#include "CalculatorWindow.h"

class TestCalculatorEngine : public QObject {
    Q_OBJECT

private slots:
    void testInitialState();
    void testBasicArithmetic();
    void testDecimalInput();
    void testChainedOperationsAndOperatorSwitch();
    void testRepeatedEquals();
    void testDivisionByZeroAndRecovery();
    void testClearClearEntryAndBackspace();
    void testToggleSignAndPercent();
    void testGuiButtonClicks();
    void testGuiKeyboardInput();
};

void TestCalculatorEngine::testInitialState() {
    CalculatorEngine engine;
    QCOMPARE(engine.displayText(), std::string("0"));
    QCOMPARE(engine.expressionText(), std::string(""));
    QVERIFY(!engine.hasError());
}

void TestCalculatorEngine::testBasicArithmetic() {
    CalculatorEngine engine;

    // 12 + 8 = 20
    engine.inputDigit('1');
    engine.inputDigit('2');
    engine.setOperator(CalculatorEngine::Operator::Add);
    engine.inputDigit('8');
    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("20"));
    QCOMPARE(engine.expressionText(), std::string("12 + 8 ="));

    // 20 - 5 = 15
    engine.setOperator(CalculatorEngine::Operator::Subtract);
    engine.inputDigit('5');
    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("15"));

    // 15 * 4 = 60
    engine.setOperator(CalculatorEngine::Operator::Multiply);
    engine.inputDigit('4');
    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("60"));

    // 60 / 8 = 7.5
    engine.setOperator(CalculatorEngine::Operator::Divide);
    engine.inputDigit('8');
    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("7.5"));
}

void TestCalculatorEngine::testDecimalInput() {
    CalculatorEngine engine;

    // Leading decimal point creates "0." and ignores duplicate dots
    engine.inputDecimal();
    engine.inputDecimal();
    engine.inputDigit('1');
    QCOMPARE(engine.displayText(), std::string("0.1"));

    // 0.1 + 0.2 = 0.3 (cleanly formatted without floating-point noise)
    engine.setOperator(CalculatorEngine::Operator::Add);
    engine.inputDecimal();
    engine.inputDigit('2');
    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("0.3"));
}

void TestCalculatorEngine::testChainedOperationsAndOperatorSwitch() {
    CalculatorEngine engine;

    // 2 + 3 * 4 = 20 (immediate execution model)
    engine.inputDigit('2');
    engine.setOperator(CalculatorEngine::Operator::Add);
    engine.inputDigit('3');
    engine.setOperator(CalculatorEngine::Operator::Multiply);
    QCOMPARE(engine.displayText(), std::string("5"));
    engine.inputDigit('4');
    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("20"));

    // Changing pending operator before entering second operand: 9 + -> - 4 = 5
    engine.clearAll();
    engine.inputDigit('9');
    engine.setOperator(CalculatorEngine::Operator::Add);
    engine.setOperator(CalculatorEngine::Operator::Subtract);
    engine.inputDigit('4');
    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("5"));
}

void TestCalculatorEngine::testRepeatedEquals() {
    CalculatorEngine engine;

    engine.inputDigit('5');
    engine.setOperator(CalculatorEngine::Operator::Add);
    engine.inputDigit('3');
    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("8"));

    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("11"));

    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("14"));
}

void TestCalculatorEngine::testDivisionByZeroAndRecovery() {
    CalculatorEngine engine;

    engine.inputDigit('7');
    engine.setOperator(CalculatorEngine::Operator::Divide);
    engine.inputDigit('0');
    engine.evaluate();

    QVERIFY(engine.hasError());
    QCOMPARE(engine.displayText(), std::string("Error"));

    // Typing a new digit recovers cleanly from Error state
    engine.inputDigit('4');
    QVERIFY(!engine.hasError());
    QCOMPARE(engine.displayText(), std::string("4"));
    QCOMPARE(engine.expressionText(), std::string(""));
}

void TestCalculatorEngine::testClearClearEntryAndBackspace() {
    CalculatorEngine engine;

    engine.inputDigit('1');
    engine.inputDigit('2');
    engine.inputDigit('3');
    engine.backspace();
    QCOMPARE(engine.displayText(), std::string("12"));

    engine.setOperator(CalculatorEngine::Operator::Add);
    engine.inputDigit('9');
    engine.inputDigit('9');
    engine.clearEntry();
    QCOMPARE(engine.displayText(), std::string("0"));

    // Pending operation is preserved after CE: 12 + 8 = 20
    engine.inputDigit('8');
    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("20"));

    // Clear all resets everything
    engine.clearAll();
    QCOMPARE(engine.displayText(), std::string("0"));
    QCOMPARE(engine.expressionText(), std::string(""));
}

void TestCalculatorEngine::testToggleSignAndPercent() {
    CalculatorEngine engine;

    engine.inputDigit('5');
    engine.toggleSign();
    QCOMPARE(engine.displayText(), std::string("-5"));
    engine.toggleSign();
    QCOMPARE(engine.displayText(), std::string("5"));

    // 200 + 10% = 220
    engine.clearAll();
    engine.inputDigit('2');
    engine.inputDigit('0');
    engine.inputDigit('0');
    engine.setOperator(CalculatorEngine::Operator::Add);
    engine.inputDigit('1');
    engine.inputDigit('0');
    engine.applyPercent();
    QCOMPARE(engine.displayText(), std::string("20"));
    engine.evaluate();
    QCOMPARE(engine.displayText(), std::string("220"));

    // Standalone 50% = 0.5
    engine.clearAll();
    engine.inputDigit('5');
    engine.inputDigit('0');
    engine.applyPercent();
    QCOMPARE(engine.displayText(), std::string("0.5"));
}

void TestCalculatorEngine::testGuiButtonClicks() {
    CalculatorWindow window;
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));

    auto* btn1 = window.findChild<QPushButton*>(QStringLiteral("btn1"));
    auto* btn2 = window.findChild<QPushButton*>(QStringLiteral("btn2"));
    auto* btnAdd = window.findChild<QPushButton*>(QStringLiteral("btnAdd"));
    auto* btn3 = window.findChild<QPushButton*>(QStringLiteral("btn3"));
    auto* btnEquals = window.findChild<QPushButton*>(QStringLiteral("btnEquals"));
    auto* btnClear = window.findChild<QPushButton*>(QStringLiteral("btnClear"));

    QVERIFY(btn1 && btn2 && btnAdd && btn3 && btnEquals && btnClear);

    QTest::mouseClick(btn1, Qt::LeftButton);
    QTest::mouseClick(btn2, Qt::LeftButton);
    QTest::mouseClick(btnAdd, Qt::LeftButton);
    QTest::mouseClick(btn3, Qt::LeftButton);
    QTest::mouseClick(btnEquals, Qt::LeftButton);

    QCOMPARE(window.displayText(), QStringLiteral("15"));
    QCOMPARE(window.expressionText(), QStringLiteral("12 + 3 ="));

    QTest::mouseClick(btnClear, Qt::LeftButton);
    QCOMPARE(window.displayText(), QStringLiteral("0"));
    QCOMPARE(window.expressionText(), QStringLiteral(""));
}

void TestCalculatorEngine::testGuiKeyboardInput() {
    CalculatorWindow window;
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));

    QTest::keyClick(&window, Qt::Key_8);
    QTest::keyClick(&window, Qt::Key_Asterisk);
    QTest::keyClick(&window, Qt::Key_9);
    QTest::keyClick(&window, Qt::Key_Return);

    QCOMPARE(window.displayText(), QStringLiteral("72"));

    QTest::keyClick(&window, Qt::Key_Escape);
    QCOMPARE(window.displayText(), QStringLiteral("0"));
}

QTEST_MAIN(TestCalculatorEngine)
#include "TestCalculatorEngine.moc"
