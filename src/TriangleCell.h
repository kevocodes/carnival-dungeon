#ifndef TRIANGLECELL_H
#define TRIANGLECELL_H

#include <array>
#include <QGraphicsPolygonItem>

class TriangleCell
{
public:
  int row, col;
  bool pointingUp;
  bool isWall;
  bool isGoal;
  bool isStart;
  QGraphicsPolygonItem *polygonItem;
  std::array<TriangleCell *, 3> neighbors;

  TriangleCell(int r, int c, bool up);
  void setNeighbor(int idx, TriangleCell *neigh);
};

#endif // TRIANGLECELL_H
