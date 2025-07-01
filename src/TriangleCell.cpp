#include "TriangleCell.h"

TriangleCell::TriangleCell(int r, int c, bool up)
    : row(r), col(c), pointingUp(up),
      isWall(false), isGoal(false), isStart(false),
      givesDisguise(Disguise::None),
      requiredDisguise(Disguise::None),
      wallOnEven(false), wallOnOdd(false),
      tileItem(nullptr)
{
    neighbors.fill(nullptr); // Inicializa el array de vecinos a nullptr
}

// Setea un vecino en la posición indicada (0, 1 o 2)
void TriangleCell::setNeighbor(int idx, TriangleCell* neigh) {
    if (idx >= 0 && idx < 3)
        neighbors[idx] = neigh;
}
