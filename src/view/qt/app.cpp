#include "PackageWindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    PackageWindow win;
    win.show();

    return app.exec();
}
