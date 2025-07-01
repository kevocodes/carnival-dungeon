#include <QApplication>
#include <QStackedWidget>
#include <QFontDatabase>

#include "AssetManager.h"
#include "StartScreen.h"
#include "GuiMainWindow.h"
#include "MapEditor.h"
#include "SoundManager.h"

int main(int argc, char *argv[])
{
  // Inicializar la aplicación Qt
  QApplication app(argc, argv);

  // Inicializar el gestor de sonido
  SoundManager &soundManager = SoundManager::instance();
  soundManager.playMusic(MusicMood::MainMenu);

  // Definir la fuente a utilizar
  int fontId = QFontDatabase::addApplicationFont(":/fonts/MinimalPixelv2.ttf");
  if (fontId < 0)
  {
    qWarning("No se pudo cargar MinimalPixel.ttf");
  }
  else
  {
    QString family = QFontDatabase::applicationFontFamilies(fontId).at(0);
    QFont pixelFont(family);
    app.setFont(pixelFont);
  }

  // Cargar los assets necesarios
  AssetManager::loadAssets();

  // Crear la ventana principal con un QStackedWidget
  QStackedWidget stack;
  auto *start = new StartScreen;
  auto *game = new GuiMainWindow;
  auto *editor = new MapEditor;

  stack.addWidget(start);  // idx 0 - Pantalla de inicio
  stack.addWidget(game);   // idx 1 - Ventana principal del juego
  stack.addWidget(editor); // idx 2 - Editor de mapas
  stack.setCurrentIndex(0);
  stack.resize(800, 600);
  stack.setWindowTitle("Carnival Dungeon - Grupo 23");
  stack.setMinimumSize(800, 600);
  stack.show();

  // Desde la pantalla de inicio: Play → juego; Map Editor → editor
  QObject::connect(start, &StartScreen::playRequested, [&]() {
    stack.setCurrentIndex(1);
    soundManager.playMusic(MusicMood::Game);
  });

  QObject::connect(start, &StartScreen::mapEditorRequested, [&]() {
    stack.setCurrentIndex(2);
    soundManager.playMusic(MusicMood::Editor);
  });

  // Desde GUI y editor: botón “Back” regresa al menú
  QObject::connect(game, &GuiMainWindow::backToMenuRequested, [&](){ 
    stack.setCurrentIndex(0);
    soundManager.playMusic(MusicMood::MainMenu);
  });

  QObject::connect(editor, &MapEditor::backToMenuRequested, [&]() {
    stack.setCurrentIndex(0);
    soundManager.playMusic(MusicMood::MainMenu);
  });

  return app.exec();
}
