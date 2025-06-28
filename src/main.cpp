#include <QApplication>
#include <QStackedWidget>
#include "AssetManager.h"
#include "GuiMainWindow.h"
#include "StartScreen.h"

int main(int argc, char *argv[])
{
  QApplication app(argc, argv);
  AssetManager::loadAssets();

  // 1) Crea el stacked
  QStackedWidget w;
  auto *start = new StartScreen;
  auto *game = new GuiMainWindow;

  w.addWidget(start); // índice 0
  w.addWidget(game);  // índice 1
  w.setCurrentIndex(0);

  // 2) Conecta los botones
  QObject::connect(start, &StartScreen::playRequested, [&]() {
    w.setCurrentIndex(1);
  });


  QObject::connect(start, &StartScreen::mapEditorRequested, [&]() {
    // aquí lanzarías tu editor de mapas… 
  });

  QObject::connect(game, &GuiMainWindow::backToMenuRequested, [&]()
                   { w.setCurrentIndex(0); });

  w.resize(800, 600);

  w.show();
  return app.exec();
}
