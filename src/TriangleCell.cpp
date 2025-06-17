#include "TriangleCell.h"

TriangleCell::TriangleCell(int r, int c, bool up)
    : row(r), col(c), pointingUp(up), isWall(false), isGoal(false), polygonItem(nullptr), isStart(false)
{
  neighbors.fill(nullptr);
}

void TriangleCell::setNeighbor(int idx, TriangleCell *neigh)
{
  if (idx >= 0 && idx < 3)
    neighbors[idx] = neigh;
}
