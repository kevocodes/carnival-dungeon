// src/TriangularGrid.cpp

#include "TriangularGrid.h"
#include "TriangleCell.h"
#include <QGraphicsScene>
#include <QPen>
#include <QBrush>
#include <QPointF>
#include <QPolygonF>
#include <cmath>


TriangularGrid::TriangularGrid(int R, int C)
    : rows(R), cols(C),
      grid(R, std::vector<TriangleCell*>(C, nullptr))
{
    // 1) Crear celdas con orientación alterna
    for(int r = 0; r < rows; ++r){
        for(int c = 0; c < cols; ++c){
            bool up = ((r + c) % 2 == 0);
            grid[r][c] = new TriangleCell(r, c, up);
        }
    }

    // 2) Enlazar vecinos: dos por las caras inclinadas (mismo row)
    //    y uno por la cara horizontal (arriba o abajo)
    for(int r = 0; r < rows; ++r){
        for(int c = 0; c < cols; ++c){
            TriangleCell* cell = grid[r][c];
            int idx = 0;

            // Vecino izquierda (slanted edge)
            if (c - 1 >= 0)
                cell->setNeighbor(idx++, grid[r][c - 1]);

            // Vecino derecha (slanted edge)
            if (c + 1 < cols)
                cell->setNeighbor(idx++, grid[r][c + 1]);

            // Vecino horizontal (base del triángulo)
            if (cell->pointingUp) {
                // ▲ base abajo ⇒ vecino en row+1
                if (r + 1 < rows)
                    cell->setNeighbor(idx++, grid[r + 1][c]);
            } else {
                // ▼ base arriba ⇒ vecino en row-1
                if (r - 1 >= 0)
                    cell->setNeighbor(idx++, grid[r - 1][c]);
            }
        }
    }
}

TriangularGrid::~TriangularGrid(){
    for(auto& row : grid)
        for(auto* cell : row)
            delete cell;
}

void TriangularGrid::addToScene(QGraphicsScene* scene, float side) {
    // Altura de un triángulo equilátero de lado 'side'
    const float h = side * std::sqrt(3.0f) / 2.0f;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            TriangleCell* cell = grid[r][c];
            // Offset base de la celda
            QPointF p0(c * (side / 2.0f), r * h);

            QPolygonF poly;
            if (cell->pointingUp) {
                // ▲ vértice superior y base abajo
                poly << p0 + QPointF(side * 0.5f, 0)
                     << p0 + QPointF(0,            h)
                     << p0 + QPointF(side,         h);
            } else {
                // ▼ vértice inferior y base arriba
                poly << p0 + QPointF(0,            0)
                     << p0 + QPointF(side,         0)
                     << p0 + QPointF(side * 0.5f,  h);
            }

            QPen pen(Qt::black);
            pen.setWidth(0);
            pen.setCosmetic(true);
            auto item = scene->addPolygon(poly, pen, QBrush(Qt::white));
            cell->polygonItem = item;
        }
    }
}
