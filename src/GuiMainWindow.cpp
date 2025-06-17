#include "GuiMainWindow.h"
#include <QGraphicsView>
#include <QMouseEvent>
#include <QBrush>
#include <QMessageBox>
#include <QVector>
#include <QPair>

// Función auxiliar para mostrar Disguise en texto
static QString disguiseToString(Disguise d) {
    switch(d) {
      case Disguise::None:     return "None";
      case Disguise::Clown:    return "Clown";
      case Disguise::Vampire:  return "Vampire";
      case Disguise::Princess: return "Princess";
    }
    return "";
}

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

  // 6) Define celdas de disfraces
  grid->grid[2][2]->givesDisguise    = Disguise::Clown;
  grid->grid[3][5]->givesDisguise    = Disguise::Vampire;
  grid->grid[4][7]->givesDisguise    = Disguise::Princess;

  // 7) Define zonas que requieren disfraz
  grid->grid[4][2]->requiredDisguise = Disguise::Clown;
  grid->grid[6][6]->requiredDisguise = Disguise::Vampire;
  grid->grid[7][7]->requiredDisguise = Disguise::Princess;

  // 8) Zonas que cambian de muro según par/impar (ejemplos)
  grid->grid[1][5]->wallOnEven = true;  // muro en turnos pares
  grid->grid[2][6]->wallOnOdd  = true;  // muro en turnos impares

  // 9) Posición inicial [0][0]
  currentCell = grid->grid[0][0];
  highlightCell(currentCell);

  updateWindowTitle();
  resize(800, 600);
}

GuiMainWindow::~GuiMainWindow()
{
  delete grid;
}

void GuiMainWindow::highlightCell(TriangleCell* cell) {
    bool evenTurn = (turnCount % 2) == 0;

    for(int r = 0; r < grid->rows; ++r) {
        for(int c = 0; c < grid->cols; ++c) {
            auto* tc = grid->grid[r][c];

            // Colores por defecto
            QBrush brush(Qt::white);
            QPen   pen(Qt::black);
            pen.setWidth(0);
            pen.setCosmetic(true);

            // 1) Muros
            if(tc->isWall) {
                brush = QBrush(Qt::black);
            }
            // 2) Dynamic wall según par/impar
            else if(evenTurn && tc->wallOnEven) {
                brush = QBrush(Qt::darkGray);
            }
            else if(!evenTurn && tc->wallOnOdd) {
                brush = QBrush(Qt::darkGray);
            }
            // 3) Meta
            else if(tc->isGoal) {
                brush = QBrush(Qt::green);
            }
            // 4) Inicio
            else if(tc->isStart) {
                brush = QBrush(Qt::blue);
            }
            // 5) Celdas que dan un disfraz (fondo pastel)
            else if(tc->givesDisguise != Disguise::None) {
                switch(tc->givesDisguise) {
                    case Disguise::Clown:    brush = QBrush(QColor(255,200,200)); break;
                    case Disguise::Vampire:  brush = QBrush(QColor(200,200,255)); break;
                    case Disguise::Princess: brush = QBrush(QColor(200,255,200)); break;
                    default: break;
                }
            }

            // 5) Celdas que requieren un disfraz: relleno semitransparente + borde grueso
            if(tc->requiredDisguise != Disguise::None) {
                QColor reqColor;
                switch(tc->requiredDisguise) {
                    case Disguise::Clown:    reqColor = QColor(200, 0,   0  ); break;
                    case Disguise::Vampire:  reqColor = QColor(0,   0,   200); break;
                    case Disguise::Princess: reqColor = QColor(0,   150, 0  ); break;
                    default: reqColor = QColor(128,128,128); break;
                }
                // relleno translucido
                brush = QBrush(QColor(reqColor.red(),
                                     reqColor.green(),
                                     reqColor.blue(),
                                     100));  // alpha 100/255
                // borde grueso
                pen = QPen(reqColor);
                pen.setWidth(3);
                pen.setCosmetic(true);
            }

            tc->polygonItem->setBrush(brush);
            tc->polygonItem->setPen(pen);
        }
    }

    // 6) Resalte de la celda actual
    {
      QBrush selBrush(Qt::yellow);
      QPen   selPen(Qt::black);
      selPen.setWidth(0);
      selPen.setCosmetic(true);
      cell->polygonItem->setBrush(selBrush);
      cell->polygonItem->setPen(selPen);
    }
}

void GuiMainWindow::updateWindowTitle() {
    setWindowTitle(
      QString("SIMU PROYECTO – Batería: %1 – Disfraz: %2 – Turno: %3")
        .arg(battery)
        .arg(disguiseToString(currentDisguise))
        .arg(turnCount)
    );
}

bool GuiMainWindow::canMoveTo(TriangleCell* dest) {
    if(gameOver) return false;
    if(battery <= 0) return false;
    // static wall
    if(dest->isWall) return false;
    // dynamic wall
    bool evenTurn = (turnCount % 2) == 0;
    if((evenTurn && dest->wallOnEven) || (!evenTurn && dest->wallOnOdd))
        return false;
    // required disguise
    if(dest->requiredDisguise != Disguise::None &&
       dest->requiredDisguise != currentDisguise)
        return false;
    // vecino
    for(auto* n : currentCell->neighbors)
        if(n == dest) return true;
    return false;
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

            // recoger disfraz si hay
            if(tc->givesDisguise != Disguise::None) {
              currentDisguise = tc->givesDisguise;
              tc->givesDisguise = Disguise::None;
            }

            // incrementar turno
            turnCount++;

            // Movemos el jugador y lo resaltamos
            currentCell = tc;
            highlightCell(currentCell);
            updateWindowTitle();


            // Si además es la meta y aún no ha terminado el juego
            if (tc->isGoal)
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
