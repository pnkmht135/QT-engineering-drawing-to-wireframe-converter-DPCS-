#include "mainwindow.h"
// #include "../Cfiles/structs.h"
// #include "../Cfiles/buildBREP.h"
#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QLine>
#include <QPainter>
#include <QApplication>
#include <QLocale>
#include "mainwindow.h" // Include your main window header

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // Set the locale to C for consistent decimal handling
    QLocale::setDefault(QLocale(QLocale::C));

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "untitled_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    MainWindow w;


    w.show();
    return a.exec();
}
