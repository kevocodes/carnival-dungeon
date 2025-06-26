#include "GuiMainWindow.h"
#include "MapLoader.h"

#include "ZoomableView.h"

#include <QMouseEvent>
#include <QMessageBox>
#include <QMenuBar>
#include <QFileDialog>
#include <QCoreApplication>
#include <QRectF>
#include <QStatusBar>
#include <QPushButton>
#include <QQueue>
#include <QColor>
#include <QBrush>
#include <QPen>
#include <QColor>
#include<QTimer>


// Función auxiliar para mostrar Disguise en texto
static QString disguiseToString(Disguise d)
{
  switch (d)
  {
  case Disguise::None:
    return "None";
  case Disguise::Clown:
    return "Clown";
  case Disguise::Vampire:
    return "Vampire";
  case Disguise::Princess:
    return "Princess";
  }
  return "";
}

GuiMainWindow::GuiMainWindow(QWidget *parent)
    : QMainWindow(parent),
      scene(new QGraphicsScene(this)),
      grid(new TriangularGrid(10, 10)),
      view(nullptr)
{
  // 1) Vista y escena
  view = new ZoomableView(scene, this);
  view->setRenderHint(QPainter::Antialiasing, false);
  setCentralWidget(view);
  view->viewport()->installEventFilter(this);
  setCentralWidget(view);

  // 2) Menús y HUD
  setupMenus();
  setupHUD();

  // 3) Cargar mapa por defecto
  currentMapPath = QCoreApplication::applicationDirPath() + "/maps/default.map";
  if (!loadLevel(currentMapPath))
  {
    QMessageBox::critical(this, "Error", "No se pudo cargar el mapa por defecto.");
  }

  resize(800, 600);
}

GuiMainWindow::~GuiMainWindow()
{
  delete grid;
}

// ——— CREAR EL HUD ———
void GuiMainWindow::setupHUD() {
    // Creamos los labels
    batteryLabel  = new QLabel(this);
    disguiseLabel = new QLabel(this);
    turnLabel     = new QLabel(this);

    // Añadimos como widgets permanentes en la barra de estado
    statusBar()->addPermanentWidget(batteryLabel);
    statusBar()->addPermanentWidget(disguiseLabel);
    statusBar()->addPermanentWidget(turnLabel);

    // Pintamos la primera vez
    updateHUD();
}

// ——— ACTUALIZAR HUD ———
void GuiMainWindow::updateHUD() {
    batteryLabel->setText(
        QString("🔋 %1").arg(battery)
    );
    disguiseLabel->setText(
        QString("🎭 %1").arg(disguiseToString(currentDisguise))
    );
    turnLabel->setText(
        QString("🔄 %1")
            .arg((turnCount % 2)==0 ? "Par" : "Impar")
    );
}

// ——— ACTUALIZAR TITULO Y HUD ———
void GuiMainWindow::updateWindowTitle() {
    setWindowTitle(
        QString("SIMU PROYECTO – Batería: %1 – Disfraz: %2 – Turno: %3")
          .arg(battery)
          .arg(disguiseToString(currentDisguise))
          .arg(turnCount)
    );
    updateHUD();  // <— refresca el HUD en cada cambio
}

// Configura la barra de menús y conecta acciones
void GuiMainWindow::setupMenus()
{
  // Archivo → Cargar mapa…
  auto *fileMenu = menuBar()->addMenu("Archivo");
  QAction *loadAct = fileMenu->addAction("Cargar mapa…");
  connect(loadAct, &QAction::triggered, this, &GuiMainWindow::loadMap);

  // Nivel → Reiniciar nivel, Mostrar solución
  auto *levelMenu = menuBar()->addMenu("Nivel");
  QAction *resetAct = levelMenu->addAction("Reiniciar nivel");
  connect(resetAct, &QAction::triggered, this, &GuiMainWindow::resetLevel);

  QAction *solveAct = levelMenu->addAction("Mostrar solución");
  connect(solveAct, &QAction::triggered, this, &GuiMainWindow::showShortestPath);

  // Nueva acción: Reset Zoom
  QAction *zoomResetAct = levelMenu->addAction("Reset Zoom");
  connect(zoomResetAct, &QAction::triggered, this, &GuiMainWindow::resetZoom);
}

// Carga un nivel desde fichero y lo inicializa
bool GuiMainWindow::loadLevel(const QString &path)
{
  auto *newGrid = MapLoader::loadFromFile(path);
  if (!newGrid)
    return false;

  // Limpia escena y reemplaza grid
  delete grid;
  grid = newGrid;
  scene->clear();
  grid->addToScene(scene, 50.0f);

  // ——— CENTRAR LA VISTA EN EL MAPA ———
  // 1) Calcula el rectángulo que ocupan todos los items
  QRectF bounds = scene->itemsBoundingRect();
  // 2) Ajusta el sceneRect para que la vista pueda hacer scroll si es necesario
  scene->setSceneRect(bounds);
  // 3) Centra la vista en el centro de ese rectángulo
  view->centerOn(bounds.center());

  // Busca celda Start
  currentCell = nullptr;
  for (int r = 0; r < grid->rows; ++r)
  {
    for (int c = 0; c < grid->cols; ++c)
    {
      if (grid->grid[r][c]->isStart)
      {
        currentCell = grid->grid[r][c];
        break;
      }
    }
    if (currentCell)
      break;
  }
  if (!currentCell)
    currentCell = grid->grid[0][0];

  // Reiniciar estado de juego
  gameOver = false;
  battery = 100;
  currentDisguise = Disguise::None;
  turnCount = 0;

  highlightCell(currentCell);
  updateWindowTitle();

  // ——> Centrar la vista en la celda de inicio, conservando el zoom actual
  view->centerOn(currentCell->polygonItem);
  return true;
}

// SLOT: abre un diálogo para elegir un mapa y lo carga
void GuiMainWindow::loadMap()
{
  QString fileName = QFileDialog::getOpenFileName(
      this, "Seleccionar mapa", QCoreApplication::applicationDirPath(),
      "Map Files (*.map *.txt);;All Files (*)");
  if (fileName.isEmpty())
    return;
  if (loadLevel(fileName))
  {
    currentMapPath = fileName;
  }
  else
  {
    QMessageBox::warning(this, "Error", "Formato de mapa inválido.");
  }
}

// SLOT: reinicia el nivel actual recargando currentMapPath
void GuiMainWindow::resetLevel()
{
  if (!currentMapPath.isEmpty())
  {
    loadLevel(currentMapPath);
  }
}

// SLOT: mostrar solución (pendiente de implementar)
void GuiMainWindow::showSolution()
{
  QMessageBox::information(this, "Solución", "¡Funcionalidad pendiente!");
}

// SLOT: resetea el zoom de la vista al estado original
void GuiMainWindow::resetZoom()
{
  if (view)
  {
    view->resetTransform();
    // opcional: centrar en la celda actual
    view->centerOn(currentCell->polygonItem);
  }
}

void GuiMainWindow::highlightCell(TriangleCell *cell)
{
  bool evenTurn = (turnCount % 2) == 0;

  for (int r = 0; r < grid->rows; ++r)
  {
    for (int c = 0; c < grid->cols; ++c)
    {
      auto *tc = grid->grid[r][c];

      // Colores por defecto
      QBrush brush(Qt::white);
      QPen pen(Qt::black);
      pen.setWidth(0);
      pen.setCosmetic(true);

      // 1) Muros
      if (tc->isWall)
      {
        brush = QBrush(Qt::black);
      }
      // 2) Dynamic wall según par/impar
      else if (evenTurn && tc->wallOnEven)
      {
        brush = QBrush(Qt::darkGray);
      }
      else if (!evenTurn && tc->wallOnOdd)
      {
        brush = QBrush(Qt::darkGray);
      }
      // 3) Meta
      else if (tc->isGoal)
      {
        brush = QBrush(Qt::green);
      }
      // 4) Inicio
      else if (tc->isStart)
      {
        brush = QBrush(Qt::blue);
      }
      // 5) Celdas que dan un disfraz (fondo pastel)
      else if (tc->givesDisguise != Disguise::None)
      {
        switch (tc->givesDisguise)
        {
        case Disguise::Clown:
          brush = QBrush(QColor(255, 200, 200));
          break;
        case Disguise::Vampire:
          brush = QBrush(QColor(200, 200, 255));
          break;
        case Disguise::Princess:
          brush = QBrush(QColor(200, 255, 200));
          break;
        default:
          break;
        }
      }

      // 5) Celdas que requieren un disfraz: relleno semitransparente + borde grueso
      if (tc->requiredDisguise != Disguise::None)
      {
        QColor reqColor;
        switch (tc->requiredDisguise)
        {
        case Disguise::Clown:
          reqColor = QColor(200, 0, 0);
          break;
        case Disguise::Vampire:
          reqColor = QColor(0, 0, 200);
          break;
        case Disguise::Princess:
          reqColor = QColor(0, 150, 0);
          break;
        default:
          reqColor = QColor(128, 128, 128);
          break;
        }
        // relleno translucido
        brush = QBrush(QColor(reqColor.red(),
                              reqColor.green(),
                              reqColor.blue(),
                              100)); // alpha 100/255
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
    QPen selPen(Qt::black);
    selPen.setWidth(0);
    selPen.setCosmetic(true);
    cell->polygonItem->setBrush(selBrush);
    cell->polygonItem->setPen(selPen);
  }
}

bool GuiMainWindow::canMoveTo(TriangleCell *dest)
{
  if (gameOver)
    return false;
  if (battery <= 0)
    return false;
  // static wall
  if (dest->isWall)
    return false;
  // dynamic wall
  bool evenTurn = (turnCount % 2) == 0;
  if ((evenTurn && dest->wallOnEven) || (!evenTurn && dest->wallOnOdd))
    return false;
  // required disguise
  if (dest->requiredDisguise != Disguise::None &&
      dest->requiredDisguise != currentDisguise)
    return false;
  // vecino
  for (auto *n : currentCell->neighbors)
    if (n == dest)
      return true;
  return false;
}

bool GuiMainWindow::eventFilter(QObject *obj, QEvent *ev)
{
  // Si estamos en modo pan (la manita), no procesamos clics como movimiento
  if (view && view->dragMode() == QGraphicsView::ScrollHandDrag)
    return false;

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
            if (tc->givesDisguise != Disguise::None)
            {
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

void GuiMainWindow::showShortestPath() {
    struct State {
        TriangleCell* cell;
        int battery;
        Disguise disguise;
        int turn;
        QVector<TriangleCell*> path;
    };
  // Breadth First Search
    QQueue<State> q;
    QSet<QString> visited;//Set de visitados

    q.enqueue({currentCell, battery, currentDisguise, turnCount, {currentCell}});

    while (!q.isEmpty()) {
        State s = q.dequeue();
        TriangleCell* cur = s.cell;

        if (cur->isGoal) {
          
            highlightCell(currentCell);

            // Dibujamos el camino
            drawPath(s.path);
            return;
        }

        if (s.battery <= 0) continue; // si se acaba la bateria para

        QString key = QString("%1,%2,%3,%4")
                          .arg(cur->row)
                          .arg(cur->col)
                          .arg(static_cast<int>(s.disguise))
                          .arg(s.turn % 2);

        if (visited.contains(key)) continue;
        visited.insert(key);

        for (TriangleCell* n : cur->neighbors) {
            if (!n) continue;

            bool evenTurn = (s.turn % 2 == 0); // verificamos si es un turno par
            if (n->isWall) continue;// si es muro no procede a moverse a esa casilla
            if ((evenTurn && n->wallOnEven) || (!evenTurn && n->wallOnOdd)) continue;//si es muro en un turno par o impar no procede a moverse a esa casilla
            if (n->requiredDisguise != Disguise::None && n->requiredDisguise != s.disguise) continue; // Si requiere de un disfraz y no lo ha conseguio, no procede.

            Disguise nextDisguise = s.disguise;
            if (n->givesDisguise != Disguise::None) {
                nextDisguise = n->givesDisguise;
            }

            QVector<TriangleCell*> newPath = s.path;
            newPath.append(n);//Agregamos al camino la celda

            q.enqueue({n, s.battery - 1, nextDisguise, s.turn + 1, newPath});
        }
    }

    QMessageBox::warning(this, "Sin ruta", "No se encontró ninguna ruta válida.");
}

void GuiMainWindow::drawPath(const QVector<TriangleCell*>& path) {
    static int index = 1; 
    QTimer* timer = new QTimer(this);

    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (index >= path.size() - 1) {
            timer->stop();
            timer->deleteLater();
            index = 1;
            return;
        }

        TriangleCell* c = path[index];
        QBrush brush{QColor(255, 165, 0)};
        QPen pen{QColor(0, 0, 0)};
        pen.setCosmetic(true);
        pen.setWidth(0);
        c->polygonItem->setBrush(brush);
        c->polygonItem->setPen(pen);

        index++;
    });

    timer->start(200); // 200 ms delay between each cell
}
