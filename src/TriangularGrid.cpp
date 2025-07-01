#include "TriangularGrid.h"
#include "TriangleCell.h"
#include "DisguiseUtils.h"
#include "AssetManager.h"
#include "ScaleConfig.h"
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPointF>
#include <QDebug>
#include <Qt>
#include <cmath>

// Devuelve la clave de AssetManager para esta celda en el turno `turn`
static QString tileKeyForCell(const TriangleCell *tc, int r, int c, int turn)
{
  bool even = (turn % 2) == 0;
  QString key;
  if (tc->isVisited)
  {
    key = "visited_cell";
  }
  else if (tc->isWall)
  {
    key = "wall";
  }
  else if (tc->wallOnEven && even)
  {
    key = "changing_wall";
  }
  else if (tc->wallOnOdd && !even)
  {
    key = "changing_wall";
  }
  else if (tc->wallOnEven && !even)
  {
    key = "changing_wall_inactive";
  }
  else if (tc->wallOnOdd && even)
  {
    key = "changing_wall_inactive";
  }
  else if (tc->isGoal)
  {
    key = "goal";
  }
  else if (tc->isStart)
  {
    key = "start";
  }
  else if (tc->givesDisguise != Disguise::None)
  {
    key = "give_" + disguiseKey(tc->givesDisguise);
  }
  else if (tc->requiredDisguise != Disguise::None)
  {
    key = "requires_" + disguiseKey(tc->requiredDisguise);
  }
  else
  {
    key = "base_cell";
  }
  key += tc->pointingUp ? "_up" : "_down";
  return key;
}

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

TriangularGrid::~TriangularGrid() // Destructor
{
  for (auto &row : grid)
    for (auto *cell : row)
      delete cell;
}

// Dibuja todas las celdas en la escena
void TriangularGrid::addToScene(QGraphicsScene *scene, float side)
{
  // 1) computamos enteros pixel‐perfect
  const int halfW = int(side / 2.0f + 0.5f);
  const int triH = int(side * std::sqrt(3.0f) / 2.0f + 0.5f);

  for (int r = 0; r < rows; ++r)
  {
    for (int c = 0; c < cols; ++c)
    {
      auto *tc = grid[r][c];

      // 1) Decide la clave del sprite
      QString key = tileKeyForCell(tc, r, c, 0);

      // 2) escalamos el pixmap al tamaño exacto
      QPixmap pix = AssetManager::tilePixmap(key);
      if (pix.isNull())
        continue;

      // 1) creamos el item con el pixmap original
      auto *item = scene->addPixmap(pix);

      // 2) aplicamos el scale global
      item->setScale(SPRITE_SCALE);

      // 3) posicionamos con solape vertical
      QPointF p0(
          c * halfW,
          r * triH);

      item->setPos(p0);
      tc->tileItem = item;

      // — Establece un Z distinto si este tile da disfraz —
      if (tc->givesDisguise != Disguise::None)
      {
        item->setZValue(1.0); // un poco por encima de los demás
      }
    }
  }
}

// Refresca la escena con las celdas actuales
void TriangularGrid::refreshTiles(int turn)
{
  for (int r = 0; r < rows; ++r)
  {
    for (int c = 0; c < cols; ++c)
    {
      auto *tc = grid[r][c];
      QString key = tileKeyForCell(tc, r, c, turn);
      QPixmap pix = AssetManager::tilePixmap(key);
      tc->tileItem->setPixmap(pix);
      tc->tileItem->setScale(SPRITE_SCALE);
    }
  }
}

// Marcar como no visitadas todas las celdas
void TriangularGrid::resetVisited()
{
  for (int r = 0; r < rows; ++r)
  {
    for (int c = 0; c < cols; ++c)
    {
      grid[r][c]->isVisited = false;
    }
  }
}