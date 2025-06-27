#ifndef GUIMAINWINDOW_H
#define GUIMAINWINDOW_H

#include "PlayerItem.h"
#include <QMainWindow>
#include <QGraphicsScene>
#include <QLabel> 
#include "TriangularGrid.h"
#include "TriangleCell.h"
#include "ZoomableView.h"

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
  TriangleCell *currentCell = nullptr;
  QLabel*         batteryLabel;    // HUD: batería
  QLabel*         disguiseLabel;   // HUD: disfraz
  QLabel*         turnLabel;       // HUD: turno

  // --- Estado de juego ---
  bool gameOver = false;
  int battery = 100;
  Disguise currentDisguise = Disguise::None;
  int turnCount = 0;

  QString currentMapPath;  // ruta del mapa cargado

  // --- Lógica de juego ---

  // Resalta la celda actual (blanco→base, amarillo→actual)
  void highlightCell(TriangleCell *cell);
  // Movimiento permitido solo entre vecinos
  bool canMoveTo(TriangleCell *dest);
  // Actualizar titulo con la bateria
  void updateWindowTitle();
  // Actualiza el HUD con la bateria, disfraz y turno
  void updateHUD();

  // --- Inicializadores ---

  // Auxiliares para inicializar y pintar el nivel
  void setupMenus();
  void setupHUD();  
  bool loadLevel(const QString& path);

  PlayerItem* player = nullptr;    // puntero al sprite de jugador
  void setupPlayer();               // inicializa / reposiciona al jugador
  void updatePlayerSprite();          // cambiará el sprite según currentDisguise
};

#endif // GUIMAINWINDOW_H
