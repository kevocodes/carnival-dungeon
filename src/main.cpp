#include <QApplication>
#include <QStackedWidget>
#include "AssetManager.h"
#include "StartScreen.h"
#include "GuiMainWindow.h"
#include "MapEditor.h"

int main(int argc, char *argv[])
{
  QApplication app(argc, argv);
  AssetManager::loadAssets();

  QStackedWidget stack;
  auto *start  = new StartScreen;
  auto *game   = new GuiMainWindow;
  auto *editor = new MapEditor;

  stack.addWidget(start);   // idx 0
  stack.addWidget(game);    // idx 1
  stack.addWidget(editor);  // idx 2
  stack.setCurrentIndex(0);
  stack.resize(800, 600);
  stack.show();

  // Desde la pantalla de inicio: Play → juego; Map Editor → editor
  QObject::connect(start, &StartScreen::playRequested,  [&](){ stack.setCurrentIndex(1); });
  QObject::connect(start, &StartScreen::mapEditorRequested, [&](){ stack.setCurrentIndex(2); });

  // Desde GUI y editor: botón “Back” regresa al menú
  QObject::connect(game,   &GuiMainWindow::backToMenuRequested,   [&](){ stack.setCurrentIndex(0); });
  QObject::connect(editor, &MapEditor::backToMenuRequested,      [&](){ stack.setCurrentIndex(0); });

  return app.exec();
}
