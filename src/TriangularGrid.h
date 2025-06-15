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
};

#endif // TRIANGULARGRID_H
