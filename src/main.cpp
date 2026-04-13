#include <QApplication>

#include "frontend/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyle(QStringLiteral("Windows"));

    elevator::MainWindow window;
    window.show();
    return app.exec();
}
