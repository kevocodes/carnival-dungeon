#ifndef TRIANGLECELL_H
#define TRIANGLECELL_H

#include <QGraphicsPixmapItem>
#include "DisguiseUtils.h"
#include <array>

class TriangleCell
{
public:
  int row, col;           // Fila y columna de la celda
  bool pointingUp;        // Indica si la celda apunta hacia arriba (true) o hacia abajo (false)
  bool isWall;            // Indica si la celda es una pared
  bool isGoal;            // Indica si la celda es la meta
  bool isStart;           // Indica si la celda es el inicio
  bool isVisited = false; // Indica si la celda ha sido visitada

  Disguise givesDisguise;    // Disfraz que esta celda otorga al jugador
  Disguise requiredDisguise; // Disfraz requerido para interactuar con esta celda

  bool wallOnEven; // Indica si hay una pared en turno par
  bool wallOnOdd;  // Indica si hay una pared en turno impar

  QGraphicsPixmapItem *tileItem;           // Item gráfico asociado a la celda
  std::array<TriangleCell *, 3> neighbors; // Vecinos de la celda (0: arriba, 1: derecha, 2: izquierda)

  TriangleCell(int r, int c, bool up);
  void setNeighbor(int idx, TriangleCell *neigh);
};

#endif // TRIANGLECELL_H
