#include <QApplication>
#include "AssetManager.h"
#include "GuiMainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    AssetManager::loadAssets();
    GuiMainWindow w;
    w.show();
    return app.exec();
}
