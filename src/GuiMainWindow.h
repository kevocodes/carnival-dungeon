#ifndef GUIMAINWINDOW_H
#define GUIMAINWINDOW_H

#include "PlayerItem.h"
#include "Sidebar.h"
#include "ZoomableView.h"
#include "TriangularGrid.h"
#include "TriangleCell.h"
#include <QGraphicsScene>
#include <QMainWindow>

class GuiMainWindow : public QMainWindow
{
  Q_OBJECT
public:
  GuiMainWindow(QWidget *parent = nullptr);
  ~GuiMainWindow();

protected:
  bool eventFilter(QObject *obj, QEvent *ev) override;

private slots:
  void loadMap();      // slot para cargar un mapa desde fichero
  void resetLevel();   // slot para reiniciar el nivel actual
  void showSolution(); // slot para mostrar la solución (pendiente)
  void resetZoom();    // ← slot para resetear zoom

private:
  // --- UI principal ---
  QGraphicsScene *scene;
  TriangularGrid *grid;
  ZoomableView *view;
  Sidebar *sidebar;
  TriangleCell *currentCell = nullptr;

  // Nuevo contenedor de la vista + statusbar
  QWidget       *viewContainer;
  QStatusBar    *viewStatusBar;
  QLabel        *viewBatteryLabel;
  QLabel        *viewTurnLabel;
  QLabel        *viewDisguiseLabel;


  // --- Estado de juego ---
  bool gameOver = false;
  int battery = 50;
  int turnCount = 0;
  Disguise currentDisguise = Disguise::None;

  QString currentMapPath; // ruta del mapa cargado

  // --- Lógica de juego ---

  // Movimiento permitido solo entre vecinos
  bool canMoveTo(TriangleCell *dest);
  // Actualizar titulo con la bateria
  void updateWindowTitle();

  // --- Inicializadores ---
  
  // Inicializa la escena, vista y statusbar
  void setupViewStatusBar();
  void updateViewStatusBar();

  // Auxiliares para inicializar y pintar el nivel
  void setupMenus();
  void setupSidebar();
  bool loadLevel(const QString &path);

  // Inicializa el sprite del jugador
  PlayerItem *player = nullptr; // puntero al sprite de jugador
  void setupPlayer();           // inicializa / reposiciona al jugador
  void updatePlayerSprite();    // cambiará el sprite según currentDisguise
};

#endif // GUIMAINWINDOW_H
