#include "GuiMainWindow.h"
#include <QGraphicsView>
#include <QMouseEvent>
#include <QBrush>
#include <QMessageBox>
#include <QVector>
#include <QPair>

GuiMainWindow::GuiMainWindow(QWidget *parent)
    : QMainWindow(parent),
      scene(new QGraphicsScene(this)),
      grid(new TriangularGrid(10, 10))
{
  // 1) Vista y escena
  auto *view = new QGraphicsView(scene, this);
  setCentralWidget(view);
  view->viewport()->installEventFilter(this);

  // 2) Genera y dibuja la cuadrícula
  grid->addToScene(scene, 50.0f);

  // 3) Definir muros (fila, columna). Cambia estos valores a tu gusto.
  QVector<QPair<int, int>> walls = {
      {1, 2}, {1, 3}, {2, 3}, {4, 5}, {5, 5}, {6, 7}};

  for (auto wc : walls)
  {
    int rr = wc.first, cc = wc.second;
    if (rr >= 0 && rr < grid->rows && cc >= 0 && cc < grid->cols)
      grid->grid[rr][cc]->isWall = true;
  }

  // 4) Define la meta en la esquina inferior derecha
  int goalR = grid->rows - 1;
  int goalC = grid->cols - 1;
  grid->grid[goalR][goalC]->isGoal = true;

  // 5) Marcar la celda inicial [0][0]
  grid->grid[0][0]->isStart = true;

  // 6) Posición inicial [0][0]
  currentCell = grid->grid[0][0];
  highlightCell(currentCell);

  setWindowTitle("SIMU PROYECTO");
  resize(800, 600);
}

GuiMainWindow::~GuiMainWindow()
{
  delete grid;
}

void GuiMainWindow::highlightCell(TriangleCell *cell)
{
  // Colorea toda la malla: muros, meta, inicio, libres
  for (int r = 0; r < grid->rows; ++r)
  {
    for (int c = 0; c < grid->cols; ++c)
    {
      auto *tc = grid->grid[r][c];
      if (tc->isWall)
      {
        tc->polygonItem->setBrush(Qt::black);
      }
      else if (tc->isGoal)
      {
        tc->polygonItem->setBrush(Qt::green);
      }
      else if (tc->isStart)
      {
        tc->polygonItem->setBrush(Qt::blue);
      }
      else
      {
        tc->polygonItem->setBrush(Qt::white);
      }
    }
  }
  // Resalta la celda actual en amarillo
  cell->polygonItem->setBrush(Qt::yellow);
}

// Solo permite el movimiento si queda batería, no es muro y es vecino
bool GuiMainWindow::canMoveTo(TriangleCell *dest)
{
  if (gameOver)
    return false;
  if (battery <= 0)
    return false;
  if (dest->isWall)
    return false;
  for (auto *neigh : currentCell->neighbors)
  {
    if (neigh == dest)
      return true;
  }
  return false;
}

void GuiMainWindow::updateWindowTitle()
{
  setWindowTitle(QString("SIMU PROYECTO – Batería: %1").arg(battery));
}

bool GuiMainWindow::eventFilter(QObject *obj, QEvent *ev)
{
  // Solo nos interesa interceptar clics de ratón
  if (ev->type() == QEvent::MouseButtonPress)
  {
    // Si ya terminó el juego, consumimos el click y no movemos
    if (gameOver)
      return true;

    // Obtenemos la posición clicada en la escena
    auto *me = static_cast<QMouseEvent *>(ev);
    auto *viewport = static_cast<QWidget *>(obj);
    auto *view = qobject_cast<QGraphicsView *>(viewport->parentWidget());
    QPointF scenePt = view->mapToScene(me->pos());

    // Recorremos los items en esa posición
    for (auto *it : scene->items(scenePt))
    {
      for (int r = 0; r < grid->rows; ++r)
      {
        for (int c = 0; c < grid->cols; ++c)
        {
          TriangleCell *tc = grid->grid[r][c];
          if (tc->polygonItem == it && canMoveTo(tc))
          {
            // Consumimos un paso de batería
            battery--;
            updateWindowTitle();

            // Movemos el jugador y lo resaltamos
            currentCell = tc;
            highlightCell(currentCell);

            // Si además es la meta y aún no ha terminado el juego
            if (tc->isGoal && !gameOver)
            {
              gameOver = true;
              QMessageBox::information(this,
                                       "¡Victoria!", "¡Has alcanzado la meta!");
            }

            // Si justo acabamos de dejar la batería a 0...
            else if (battery == 0)
            {
              gameOver = true;
              QMessageBox::warning(this,
                                   "Batería agotada",
                                   "Se acabó la batería. ¡Juego terminado!");
            }

            return true; // evento consumido
          }
        }
      }
    }
  }

  // Para todo lo demás, dejamos que Qt procese el evento
  return QMainWindow::eventFilter(obj, ev);
}
