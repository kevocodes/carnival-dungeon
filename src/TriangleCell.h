#ifndef TRIANGLECELL_H
#define TRIANGLECELL_H

#include <QGraphicsPixmapItem>
#include "DisguiseUtils.h"
#include <array>

class TriangleCell
{
public:
  int row, col;
  bool pointingUp;
  bool isWall;
  bool isGoal;
  bool isStart;
  bool isVisited = false;

  Disguise givesDisguise;
  Disguise requiredDisguise;

  bool wallOnEven;
  bool wallOnOdd;

  QGraphicsPixmapItem *tileItem;
  std::array<TriangleCell *, 3> neighbors;

  TriangleCell(int r, int c, bool up);
  void setNeighbor(int idx, TriangleCell *neigh);
};

#endif // TRIANGLECELL_H
