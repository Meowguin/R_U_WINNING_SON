#include "mainwindow.h"
#include <QApplication>
#include <QIcon>
#include <QDir>
#include <QFileInfo>



int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    QString executablePath = QApplication::applicationDirPath();
    QString iconPath = executablePath + "/Icon.ico"; // Icon should be in the same folder as the executable file

    // Set the window icon
    w.setWindowIcon(QIcon(iconPath));
    qputenv("QT_LOGGING_RULES", "qt.multimedia.*=true");

    // Set the window title
    w.setWindowTitle("R_U_Winning_Son?");
    w.show();
    return a.exec();
}
