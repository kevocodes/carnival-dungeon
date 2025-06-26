#ifndef TRIANGLECELL_H
#define TRIANGLECELL_H

#include <array>
#include <QGraphicsPolygonItem>

// Enumeración de disfraces
enum class Disguise
{
  None,
  Knight,
  Skull,
  Troll,
  Viking,
  Wizard
};

class TriangleCell
{
public:
  int row, col;
  bool pointingUp;
  bool isWall;
  bool isGoal;
  bool isStart;

  Disguise givesDisguise;
  Disguise requiredDisguise;

  bool wallOnEven;
  bool wallOnOdd;

  QGraphicsPolygonItem *polygonItem;
  std::array<TriangleCell *, 3> neighbors;

  TriangleCell(int r, int c, bool up);
  void setNeighbor(int idx, TriangleCell *neigh);
};

#endif // TRIANGLECELL_H
