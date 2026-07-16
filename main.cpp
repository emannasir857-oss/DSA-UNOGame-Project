#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("UNO - DSA Project");
    app.setStyle("Fusion");

    // Dark fusion palette
    QPalette dark;
    dark.setColor(QPalette::Window,          QColor(13, 17, 23));
    dark.setColor(QPalette::WindowText,      Qt::white);
    dark.setColor(QPalette::Base,            QColor(22, 27, 34));
    dark.setColor(QPalette::AlternateBase,   QColor(30, 37, 46));
    dark.setColor(QPalette::ToolTipBase,     Qt::white);
    dark.setColor(QPalette::ToolTipText,     Qt::white);
    dark.setColor(QPalette::Text,            Qt::white);
    dark.setColor(QPalette::Button,          QColor(22, 27, 34));
    dark.setColor(QPalette::ButtonText,      Qt::white);
    dark.setColor(QPalette::BrightText,      Qt::red);
    dark.setColor(QPalette::Highlight,       QColor(231, 76, 60));
    dark.setColor(QPalette::HighlightedText, Qt::black);
    app.setPalette(dark);

    MainWindow w;
    w.resize(960, 720);
    w.show();
    return app.exec();
}
