#include "GuiMainWindow.h"
#include "MapLoader.h"
#include "ZoomableView.h"
#include "PlayerItem.h"
#include "AssetManager.h"
#include "DisguiseUtils.h"
#include "ScaleConfig.h"

#include <QMouseEvent>
#include <QMessageBox>
#include <QFileDialog>
#include <QCoreApplication>
#include <QRectF>
#include <QHBoxLayout>
#include <cmath>

GuiMainWindow::GuiMainWindow(QWidget *parent)
    : QMainWindow(parent),
      scene(new QGraphicsScene(this)),
      grid(new TriangularGrid(10, 10)),
      view(nullptr),
      sidebar(new Sidebar(this))
{
  // 1) Vista y escena
  auto *central = new QWidget(this);

  central->setAutoFillBackground(true);
  QPalette pal = central->palette();
  pal.setColor(QPalette::Window, QColor("#38170f")); // mismo fondo oscuro
  central->setPalette(pal);

  auto *h = new QHBoxLayout(central);
  h->setSpacing(0);

  // sidebar a la izquierda
  sidebar->setFixedWidth(int(260));
  h->addWidget(sidebar);

  // el view ocupa el resto
  view = new ZoomableView(scene, this);
  view->setBackgroundBrush(QBrush(QColor("#38170f")));
  view->setRenderHint(QPainter::Antialiasing, false);

  view->setFrameShape(QFrame::NoFrame);
  view->setFrameShadow(QFrame::Plain);

  view->viewport()->installEventFilter(this);
  h->addWidget(view, /*stretch=*/1);
  h->setContentsMargins(0, 0, 0, 0);
  setCentralWidget(central);

  // 2) Menús y HUD
  setupMenus();
  setupSidebar();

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

// ——— ACTUALIZAR TITULO Y HUD ———
void GuiMainWindow::updateWindowTitle()
{
  setWindowTitle(
      QString("SIMU PROYECTO – Batería: %1 – Disfraz: %2 – Turno: %3")
          .arg(battery)
          .arg(disguiseToString(currentDisguise))
          .arg((turnCount % 2) == 0 ? "Par" : "Impar"));
}

// Configura la barra de menús y conecta acciones
void GuiMainWindow::setupMenus()
{
  // sidebar → slots
  connect(sidebar, &Sidebar::solveRequested, this, &GuiMainWindow::showSolution);
  connect(sidebar, &Sidebar::restartRequested, this, &GuiMainWindow::resetLevel);
  connect(sidebar, &Sidebar::loadRequested, this, &GuiMainWindow::loadMap);
  connect(sidebar, &Sidebar::resetZoomRequested, this, &GuiMainWindow::resetZoom);
  connect(sidebar, &Sidebar::leaveRequested, qApp, &QCoreApplication::quit);
}

void GuiMainWindow::setupSidebar()
{
  sidebar->setBattery(battery);
  sidebar->setBatteryRange(battery);
  sidebar->setPortrait(
      QPixmap(QString(":/sprites/ui/pic_%1.png")
                  .arg(disguiseKey(currentDisguise))));
}

// Carga un nivel desde fichero y lo inicializa
bool GuiMainWindow::loadLevel(const QString &path)
{
  auto *newGrid = MapLoader::loadFromFile(path);
  if (!newGrid)
    return false;

  // ——— PRIMERO: Destruyo mi sprite si existe ———
  if (player)
  {
    scene->removeItem(player);
    delete player;
    player = nullptr;
  }

  // Ahora sí limpio la escena (borra TODOS los items restantes)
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
  battery = 50;
  currentDisguise = Disguise::None;
  turnCount = 0;

  updateWindowTitle();
  setupPlayer();
  setupSidebar();
  
  view->centerOn(currentCell->tileItem);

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
    view->centerOn(currentCell->tileItem);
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
          if (tc->tileItem == it && canMoveTo(tc))
          {
            // 1) Consumimos un paso de batería
            battery--;
            sidebar->setBattery(battery);

            // 2) Miramos si hay un disfraz aquí, pero NO lo aplicamos aún:
            bool willGetDisguise = (tc->givesDisguise != Disguise::None);
            Disguise pending = tc->givesDisguise;
            // -- NO hacemos tc->givesDisguise = None aquí ni updatePlayerSprite()

            // 3) Incrementamos turno y actualizamos HUD
            turnCount++;
            updateWindowTitle();

            // 4) Refresca TODOS los tiles (celdas dinámicas, now-give → base_cell, muros, etc)
            grid->refreshTiles(turnCount);

            // 5) Lógica de posición
            // calculamos el centro de la celda en escena:
            const float halfW = TILE_SIDE * 0.5f;
            const float triH = TILE_SIDE * std::sqrt(3.0f) / 2.0f;

            QPointF destCenter = tc->tileItem->pos() + QPointF(halfW, triH * 0.5f);

            QPointF srcCenter = player->pos();

            QPointF delta = destCenter - srcCenter;

            // Si el movimiento horizontal es más pronunciado que el vertical…
            PlayerItem::Direction dir;
            if (qAbs(delta.x()) > qAbs(delta.y()))
            {
              dir = (delta.x() > 0
                         ? PlayerItem::Right
                         : PlayerItem::Left);
            }
            else
            {
              dir = (delta.y() > 0
                         ? PlayerItem::Down
                         : PlayerItem::Up);
            }

            // Realizar la animación de movimiento del personaje
            player->walkTo(destCenter.x(), destCenter.y(), 300, dir);

            // 6) Si hay disfraz pendiente, lo recogemos tras la animación (un único disparo):
            if (willGetDisguise)
            {
              // duration es el mismo que walkTo():
              QTimer::singleShot(
                  300,                    // ms de la animación
                  this,                   // contexto
                  [this, pending, tc]() { // lambda que se ejecuta después
                                          // 1) Asignar el nuevo disfraz
                    currentDisguise = pending;
                    tc->givesDisguise = Disguise::None;

                    // 2) Refrescar tiles (el bloque ahora ya no “da” disfraz)
                    grid->refreshTiles(turnCount);

                    // 3) Actualizar sprite del jugador
                    updatePlayerSprite();

                    // 4) Actualizar retrato en el sidebar
                    sidebar->setPortrait(
                        QPixmap(
                            QString(":/sprites/ui/pic_%1.png")
                                .arg(disguiseKey(currentDisguise))));
                  });
            }

            // Actualizar la celda nueva celda actual
            currentCell = tc;

            // 7) Detección de meta / batería cero
            if (tc->isGoal)
            {
              gameOver = true;
              QMessageBox::information(this, "¡Victoria!", "¡Has alcanzado la meta!");
            }
            else if (battery == 0)
            {
              gameOver = true;
              QMessageBox::warning(this, "Batería agotada", "Se acabó la batería.");
            }
            return true;
          }
        }
      }
    }
  }

  // Para todo lo demás, dejamos que Qt procese el evento
  return QMainWindow::eventFilter(obj, ev);
}

// Crea el PlayerItem la primera vez o tras resetear nivel
void GuiMainWindow::setupPlayer()
{
  if (player)
  {
    scene->removeItem(player);
    delete player;
  }
  player = new PlayerItem();
  // 1) Carga sprites del personaje correspondiente a currentDisguise
  player->loadSprites(disguiseKey(currentDisguise));

  // calculamos el centro de la celda en escena:
  const float halfW = TILE_SIDE * 0.5f;
  const float triH = TILE_SIDE * std::sqrt(3.0f) / 2.0f;
  QPointF center = currentCell->tileItem->pos() + QPointF(halfW, triH * 0.5f);

  player->setPos(center);
  player->setZValue(1);
  scene->addItem(player);
}

// Actualiza solo los sprites del jugador (sin recrear el item ni cambiar posición)
void GuiMainWindow::updatePlayerSprite()
{
  if (!player)
    return;
  player->loadSprites(disguiseKey(currentDisguise));
  // Opcional: ajusta su pixmap actual a la pose idle
  player->setPixmap(
      AssetManager::characterFrames(disguiseKey(currentDisguise) + "_iddle")[0]);
}