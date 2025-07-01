#ifndef TRIANGULARGRID_H
#define TRIANGULARGRID_H

#include <vector>
class TriangleCell;
class QGraphicsScene;

class TriangularGrid {
public:
    int rows, cols;
    std::vector<std::vector<TriangleCell*>> grid;

    TriangularGrid(int R, int C);
    ~TriangularGrid();

    // Dibuja todas las celdas en la escena
    void addToScene(QGraphicsScene* scene, float side);

    // Refresca la escena con las celdas actuales
    void refreshTiles(int turn);

    // Marcar como no visitadas todas las celdas
    void resetVisited();
};

#endif // TRIANGULARGRID_H
