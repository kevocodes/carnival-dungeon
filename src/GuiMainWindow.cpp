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

    // 3) Posición inicial [0][0]
    currentCell = grid->grid[0][0];
    highlightCell(currentCell);

    setWindowTitle("SIMU PROYECTO – Movimiento Básico");
    resize(800, 600);
}

GuiMainWindow::~GuiMainWindow() {
    delete grid;
}

void GuiMainWindow::highlightCell(TriangleCell* cell) {
    // repinta todo de blanco
    for (int r = 0; r < grid->rows; ++r)
        for (int c = 0; c < grid->cols; ++c)
            grid->grid[r][c]->polygonItem->setBrush(Qt::white);

    // resalta la celda actual
    cell->polygonItem->setBrush(Qt::yellow);
}

bool GuiMainWindow::canMoveTo(TriangleCell* dest) {
    for (auto* neigh : currentCell->neighbors)
        if (neigh == dest) return true;
    return false;
}

bool GuiMainWindow::eventFilter(QObject* obj, QEvent* ev) {
    if (ev->type() == QEvent::MouseButtonPress) {
        auto* me = static_cast<QMouseEvent*>(ev);
        auto* viewport = static_cast<QWidget*>(obj);
        QGraphicsView* view = qobject_cast<QGraphicsView*>(viewport->parentWidget());
        QPointF scenePt = view->mapToScene(me->pos());

        // busca el triángulo clicado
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
