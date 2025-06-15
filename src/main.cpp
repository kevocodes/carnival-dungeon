#include <QApplication>
#include "GuiMainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    GuiMainWindow w;
    w.show();
    return app.exec();
}
