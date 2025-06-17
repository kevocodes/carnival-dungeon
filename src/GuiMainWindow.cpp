#include "GuiMainWindow.h"
#include <QGraphicsView>
#include <QMouseEvent>
#include <QBrush>

GuiMainWindow::GuiMainWindow(QWidget* parent)
    : QMainWindow(parent),
      scene(new QGraphicsScene(this)),
      grid(new TriangularGrid(10, 10))
{
    // 1) Vista y escena
    auto view = new QGraphicsView(scene, this);
    setCentralWidget(view);
    view->viewport()->installEventFilter(this);

    // 2) Genera y dibuja la cuadrícula
    grid->addToScene(scene, 50.0f);

    // 3) Definir muros (fila, columna). Cambia estos valores a tu gusto.
    QVector<QPair<int,int>> walls = {
        {1,2}, {1,3}, {2,3}, {4,5}, {5,5}
    };
    for (auto wc : walls) {
        int rr = wc.first, cc = wc.second;
        if (rr >= 0 && rr < grid->rows && cc >= 0 && cc < grid->cols)
            grid->grid[rr][cc]->isWall = true;
    }

    // 4) Posición inicial [0][0]
    currentCell = grid->grid[0][0];
    highlightCell(currentCell);

    setWindowTitle("SIMU PROYECTO");
    resize(800, 600);
}

GuiMainWindow::~GuiMainWindow() {
    delete grid;
}

// Pinta muros en negro, resto en blanco y la actual en amarillo
void GuiMainWindow::highlightCell(TriangleCell* cell) {
    for (int r = 0; r < grid->rows; ++r) {
        for (int c = 0; c < grid->cols; ++c) {
            TriangleCell* tc = grid->grid[r][c];
            if (tc->isWall) {
                tc->polygonItem->setBrush(Qt::black);
            } else {
                tc->polygonItem->setBrush(Qt::white);
            }
        }
    }
    // Resalta la celda actual
    cell->polygonItem->setBrush(Qt::yellow);
}

// Solo permite el movimiento a vecinos que NO sean muro
bool GuiMainWindow::canMoveTo(TriangleCell* dest) {
    if (dest->isWall) return false;
    for (auto* neigh : currentCell->neighbors) {
        if (neigh == dest) return true;
    }
    return false;
}

// Captura clics y mueve si es vecino y no muro
bool GuiMainWindow::eventFilter(QObject* obj, QEvent* ev) {
    if (ev->type() == QEvent::MouseButtonPress) {
        auto* me = static_cast<QMouseEvent*>(ev);
        auto* viewport = static_cast<QWidget*>(obj);
        QGraphicsView* view = qobject_cast<QGraphicsView*>(viewport->parentWidget());
        QPointF scenePt = view->mapToScene(me->pos());

        // Buscar el triángulo clicado
        auto itemsUnder = scene->items(scenePt);
        for (auto* it : itemsUnder) {
            for (int r = 0; r < grid->rows; ++r) {
                for (int c = 0; c < grid->cols; ++c) {
                    TriangleCell* tc = grid->grid[r][c];
                    if (tc->polygonItem == it) {
                        if (canMoveTo(tc)) {
                            currentCell = tc;
                            highlightCell(currentCell);
                        }
                        return true;
                    }
                }
            }
        }
    }
    return QMainWindow::eventFilter(obj, ev);
}