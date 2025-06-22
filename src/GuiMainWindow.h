#ifndef GUIMAINWINDOW_H
#define GUIMAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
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
  QGraphicsScene *scene;
  TriangularGrid *grid;
  ZoomableView *view;
  TriangleCell *currentCell = nullptr;

  bool gameOver = false;
  int battery = 100;
  Disguise currentDisguise = Disguise::None;
  int turnCount = 0;

  QString currentMapPath;  // ruta del mapa cargado

  // Resalta la celda actual (blanco→base, amarillo→actual)
  void highlightCell(TriangleCell *cell);
  // Movimiento permitido solo entre vecinos
  bool canMoveTo(TriangleCell *dest);
  // Actualizar titulo con la bateria
  void updateWindowTitle();

  // Auxiliares para inicializar y pintar el nivel
  void setupMenus();
  bool loadLevel(const QString& path);
};

#endif // GUIMAINWINDOW_H
