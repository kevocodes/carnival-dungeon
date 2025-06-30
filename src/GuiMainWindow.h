#ifndef GUIMAINWINDOW_H
#define GUIMAINWINDOW_H

#include "PlayerItem.h"
#include "Sidebar.h"
#include "ZoomableView.h"
#include "TriangularGrid.h"
#include "TriangleCell.h"
#include"GridSolver.h"

#include <QGraphicsScene>
#include <QMainWindow>
#include <QGraphicsPixmapItem>
#include <QElapsedTimer>


class GuiMainWindow : public QMainWindow
{
  Q_OBJECT
public:
  GuiMainWindow(QWidget *parent = nullptr);
  ~GuiMainWindow();

signals:
  void backToMenuRequested();

public slots:
  void leaveGame(); // slot para salir del juego y volver al menú principal

protected:
  bool eventFilter(QObject *obj, QEvent *ev) override;

private slots:
  void loadMap();      // slot para cargar un mapa desde fichero
  void resetLevel();   // slot para reiniciar el nivel actual
  void showSolution(); // slot para mostrar la solución (pendiente)
  void resetZoom();    // ← slot para resetear zoom
  void resetGame();   // slot para reiniciar el juego

private:
  // --- UI principal ---
  QGraphicsScene *scene;
  QGraphicsPixmapItem *endBannerItem = nullptr;
  QLabel *endBannerLabel = nullptr;
  TriangularGrid *grid;
  ZoomableView *view;
  Sidebar *sidebar;
  TriangleCell *currentCell = nullptr;

  // --- Contenedor de la vista + statusbar ---
  QWidget *viewContainer;
  QStatusBar *viewStatusBar;
  QLabel *viewBatteryLabel;
  QLabel *viewTurnLabel;
  QLabel *viewDisguiseLabel;

  // --- Estado de juego ---
  bool gameOver = false;
  int battery = 50;
  int turnCount = 0;
  int minTurnsToGoal = 0; // mínimo de turnos para llegar a la meta
  bool autoSolving = false; // si se está auto-resolviendo el nivel
  Disguise currentDisguise = Disguise::None;
  QString currentMapPath; // ruta del mapa cargado
  QString defaultMapPath;
  QElapsedTimer autoSolveTimer; // temporizador para medir tiempo de auto-solución


  // --- Lógica de juego ---

  // Movimiento permitido solo entre vecinos
  bool canMoveTo(TriangleCell *dest);

  // Muestra el banner de fin de juego
  void showEndBanner(bool victory);

  // Reposiciona el banner de fin de juego
  void repositionBanner();

  // Cancelar la auto-solución si se está ejecutando
  void cancelAutoSolve(); 

  // --- Inicializadores ---

  // Inicializa la escena, vista y statusbar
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
