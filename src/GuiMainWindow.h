#ifndef GUIMAINWINDOW_H
#define GUIMAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include "TriangularGrid.h"
#include "TriangleCell.h"

class GuiMainWindow : public QMainWindow
{
  Q_OBJECT
public:
  GuiMainWindow(QWidget *parent = nullptr);
  ~GuiMainWindow();

protected:
  bool eventFilter(QObject *obj, QEvent *ev) override;

private:
  QGraphicsScene *scene;
  TriangularGrid *grid;
  TriangleCell *currentCell = nullptr;
  bool gameOver = false;
  int battery = 100; 
  Disguise currentDisguise = Disguise::None;
  int turnCount = 0;

  // Resalta la celda actual (blanco→base, amarillo→actual)
  void highlightCell(TriangleCell *cell);
  // Movimiento permitido solo entre vecinos
  bool canMoveTo(TriangleCell *dest);
  // Actualizar titulo con la bateria
  void updateWindowTitle();
};

#endif // GUIMAINWINDOW_H
