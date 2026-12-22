#include "mainwindow.h"

#include <QApplication>
#include <QPalette>
#include <QStyleFactory>

static void applyUnifiedLightTheme(QApplication &app)
{
    app.setStyle(QStyleFactory::create("Fusion"));

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(0xF5, 0xF6, 0xF8));
    palette.setColor(QPalette::WindowText, QColor(0x1D, 0x1D, 0x1F));
    palette.setColor(QPalette::Base, QColor(0xFF, 0xFF, 0xFF));
    palette.setColor(QPalette::AlternateBase, QColor(0xEC, 0xEE, 0xF2));
    palette.setColor(QPalette::ToolTipBase, QColor(0xFF, 0xFF, 0xFF));
    palette.setColor(QPalette::ToolTipText, QColor(0x1D, 0x1D, 0x1F));
    palette.setColor(QPalette::Text, QColor(0x1D, 0x1D, 0x1F));
    palette.setColor(QPalette::Button, QColor(0xFF, 0xFF, 0xFF));
    palette.setColor(QPalette::ButtonText, QColor(0x1D, 0x1D, 0x1F));
    palette.setColor(QPalette::BrightText, Qt::red);
    palette.setColor(QPalette::Highlight, QColor(0x00, 0x7A, 0xFF));
    palette.setColor(QPalette::HighlightedText, QColor(0xFF, 0xFF, 0xFF));
    app.setPalette(palette);

    app.setStyleSheet(
        "QMainWindow, QDialog { background-color: #F5F6F8; }"
        "QLabel { color: #1D1D1F; font-size: 13px; }"
        "QLineEdit {"
        "  background-color: #FFFFFF;"
        "  color: #1D1D1F;"
        "  border: 1px solid #B5BCC6;"
        "  border-radius: 6px;"
        "  padding: 3px 8px;"
        "  min-height: 22px;"
        "  font-size: 13px;"
        "}"
        "QLineEdit:hover { border: 1px solid #8E96A3; }"
        "QLineEdit:focus { border: 1.5px solid #007AFF; background-color: #FFFFFF; }"
        "QLineEdit:read-only {"
        "  background-color: #EAECEF;"
        "  color: #3A3A3C;"
        "  border: 1px solid #CFD4DC;"
        "}"
        "QPushButton, QToolButton {"
        "  background-color: #007AFF;"
        "  color: #FFFFFF;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 5px 14px;"
        "  font-size: 13px;"
        "  font-weight: 500;"
        "}"
        "QPushButton:hover, QToolButton:hover { background-color: #0066D6; }"
        "QPushButton:pressed, QToolButton:pressed { background-color: #0051A8; }"
        "QTextBrowser {"
        "  background-color: #FFFFFF;"
        "  color: #1D1D1F;"
        "  border: 1px solid #CFD4DC;"
        "  border-radius: 8px;"
        "  padding: 6px;"
        "}"
    );
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("最速降线求解器");
    a.setApplicationDisplayName("最速降线求解器");
    applyUnifiedLightTheme(a);
    MainWindow w;
    w.show();
    return a.exec();
}
