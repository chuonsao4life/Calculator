#include <QApplication>

#include "CalculatorWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Calculator"));
    app.setApplicationVersion(QStringLiteral("1.0.0"));

    CalculatorWindow window;
    window.show();

    return app.exec();
}
