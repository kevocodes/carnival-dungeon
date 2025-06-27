// src/TriangularGrid.cpp

#include "TriangularGrid.h"
#include "TriangleCell.h"
#include "DisguiseUtils.h"
#include "AssetManager.h"
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPointF>
#include <QDebug>
#include <Qt>
#include <cmath>

TriangularGrid::TriangularGrid(int R, int C)
    : rows(R), cols(C),
      grid(R, std::vector<TriangleCell *>(C, nullptr))
{
  // 1) Crear celdas con orientación alterna
  for (int r = 0; r < rows; ++r)
  {
    for (int c = 0; c < cols; ++c)
    {
      bool up = ((r + c) % 2 == 0);
      grid[r][c] = new TriangleCell(r, c, up);
    }
  }

  // 2) Enlazar vecinos: dos por las caras inclinadas (mismo row)
  //    y uno por la cara horizontal (arriba o abajo)
  for (int r = 0; r < rows; ++r)
  {
    for (int c = 0; c < cols; ++c)
    {
      TriangleCell *cell = grid[r][c];
      int idx = 0;

      // Vecino izquierda (slanted edge)
      if (c - 1 >= 0)
        cell->setNeighbor(idx++, grid[r][c - 1]);

      // Vecino derecha (slanted edge)
      if (c + 1 < cols)
        cell->setNeighbor(idx++, grid[r][c + 1]);

      // Vecino horizontal (base del triángulo)
      if (cell->pointingUp)
      {
        // ▲ base abajo ⇒ vecino en row+1
        if (r + 1 < rows)
          cell->setNeighbor(idx++, grid[r + 1][c]);
      }
      else
      {
        // ▼ base arriba ⇒ vecino en row-1
        if (r - 1 >= 0)
          cell->setNeighbor(idx++, grid[r - 1][c]);
      }
    }
  }
}

TriangularGrid::~TriangularGrid()
{
  for (auto &row : grid)
    for (auto *cell : row)
      delete cell;
}

void TriangularGrid::addToScene(QGraphicsScene *scene, float side)
{
  // 1) computamos enteros pixel‐perfect
  const int halfW = int(side / 2.0f + 0.5f);
  const int triH = int(side * std::sqrt(3.0f) / 2.0f + 0.5f);
  const int overlap = 3;
  const int rowStep = triH - overlap;

  for (int r = 0; r < rows; ++r)
  {
    for (int c = 0; c < cols; ++c)
    {
      auto *tc = grid[r][c];

      // 1) Decide la clave del sprite
      bool even = ((r + c) % 2) == 0;
      QString key;
      if (tc->isWall)
        key = "wall";
      else if (even && tc->wallOnEven)
        key = "changing_wall";
      else if (!even && tc->wallOnOdd)
        key = "changing_wall_inactive";
      else if (tc->isGoal)
        key = "goal";
      else if (tc->isStart)
        key = "start";
      else if (tc->givesDisguise != Disguise::None)
        key = "give_" + disguiseKey(tc->givesDisguise);
      else if (tc->requiredDisguise != Disguise::None)
        key = "requires_" + disguiseKey(tc->requiredDisguise);
      else
        key = "base_cell";

      key += tc->pointingUp ? "_up" : "_down";

      // 2) escalamos el pixmap al tamaño exacto
      QPixmap pix = AssetManager::tilePixmap(key);
      if (pix.isNull())
        continue;
        
      QPixmap scaled = pix.scaled(
          int(side), triH,
          Qt::IgnoreAspectRatio, Qt::FastTransformation);

      // 3) posicionamos con solape vertical
      QPointF p0(
          c * halfW,
          r * rowStep
      );
      auto *item = scene->addPixmap(scaled);
      item->setPos(p0);
      tc->tileItem = item;
    }
  }
}