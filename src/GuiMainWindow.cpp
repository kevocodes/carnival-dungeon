#include "GuiMainWindow.h"
#include "MapLoader.h"
#include "ZoomableView.h"
#include "PlayerItem.h"
#include "AssetManager.h"
#include "DisguiseUtils.h"
#include "ScaleConfig.h"
#include "SoundManager.h"

#include <QMouseEvent>
#include <QMessageBox>
#include <QFileDialog>
#include <QCoreApplication>
#include <QRectF>
#include <QHBoxLayout>
#include <QStatusBar>
#include <QGraphicsOpacityEffect>
#include <QPixmap>
#include <QDebug>

#include <cmath>
#include <functional>

GuiMainWindow::GuiMainWindow(QWidget *parent)
    : QMainWindow(parent),
      scene(new QGraphicsScene(this)),
      grid(new TriangularGrid(10, 10)),
      view(nullptr),
      sidebar(new Sidebar(this)),
      viewContainer(nullptr),
      viewStatusBar(nullptr),
      viewBatteryLabel(nullptr),
      viewTurnLabel(nullptr),
      viewDisguiseLabel(nullptr)
{
  // Widget central + layout horizontal
  auto *central = new QWidget(this);
  central->setAutoFillBackground(true);
  {
    QPalette pal = central->palette();
    pal.setColor(QPalette::Window, QColor("#38170f"));
    central->setPalette(pal);
  }
  auto *h = new QHBoxLayout(central);
  h->setSpacing(0);
  h->setContentsMargins(0, 0, 0, 0);

  // Sidebar a la izquierda
  sidebar->setFixedWidth(260);
  h->addWidget(sidebar);

  // Contenedor de la vista + statusbar
  viewContainer = new QWidget(central);
  auto *vlay = new QVBoxLayout(viewContainer);
  vlay->setContentsMargins(0, 0, 0, 0);
  vlay->setSpacing(0);

  // ZoomableView
  view = new ZoomableView(scene, this);

  // ——— Overlay para el banner de game over y win ———
  endBannerLabel = new QLabel(view->viewport());
  endBannerLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
  endBannerLabel->setVisible(false);

  view->setBackgroundBrush(QBrush(QColor("#38170f")));
  view->setRenderHint(QPainter::Antialiasing, false);
  view->setFrameShape(QFrame::NoFrame);
  view->setFrameShadow(QFrame::Plain);
  view->viewport()->installEventFilter(this);
  vlay->addWidget(view, /*stretch=*/1);

  // StatusBar propio de ZoomableView
  viewStatusBar = new QStatusBar(viewContainer);
  viewStatusBar->setSizeGripEnabled(false);
  viewStatusBar->setContentsMargins(0, 0, 20, 0);
  viewStatusBar->setStyleSheet(R"(
      QStatusBar {
        background-color: #38170f;
        border: none;
      }
      QStatusBar QLabel {
        color: #DDD;
        font-weight: bold;
        font-size: 12px;
        }
    )");

  // Labels con iconos/textos
  auto makeFaded = [](QLabel *lbl, qreal opacity)
  {
    auto *fx = new QGraphicsOpacityEffect(lbl);
    fx->setOpacity(opacity); // 0.0…1.0
    lbl->setGraphicsEffect(fx);
  };

  viewTurnLabel = new QLabel(viewStatusBar);
  viewBatteryLabel = new QLabel(viewStatusBar);
  viewDisguiseLabel = new QLabel(viewStatusBar);
  makeFaded(viewTurnLabel, 0.3);
  makeFaded(viewBatteryLabel, 0.3);
  makeFaded(viewDisguiseLabel, 0.3);
  viewStatusBar->addPermanentWidget(viewTurnLabel);
  viewStatusBar->addPermanentWidget(viewBatteryLabel);
  viewStatusBar->addPermanentWidget(viewDisguiseLabel);

  vlay->addWidget(viewStatusBar); // Añadimos la barra de estado al layout

  h->addWidget(viewContainer, /*stretch=*/1); // Añadimos el contenedor de vista al layout principal

  setCentralWidget(central); // Establecemos el widget central

  // Menús, sidebar y status inicial
  setupMenus();
  setupSidebar();

  // Ruta y carga del mapa por defecto
  defaultMapPath = QCoreApplication::applicationDirPath() + "/maps/default.map";
  currentMapPath = defaultMapPath;
  if (!loadLevel(defaultMapPath)) // Si falla, mostramos un mensaje
  {
    SoundManager::instance().playSfx(Sfx::Alert);
    QMessageBox::critical(this, "Error", "Can't load default map.");
  }
}

// Destructor: libera recursos
GuiMainWindow::~GuiMainWindow()
{
  delete grid;
}

// Actualiza la barra de estado de la vista con información del juego
void GuiMainWindow::updateViewStatusBar()
{
  // Actualizamos los textos de la barra de estado
  viewBatteryLabel->setText(QString("🔋 %1").arg(battery));
  viewTurnLabel->setText(
      QString("🔄 %1").arg((turnCount % 2) == 0 ? "Even" : "Odd"));

  // Elegimos un emoji por cada Disguise
  QString disguiseEmoji;
  switch (currentDisguise)
  {
  case Disguise::None:
    disguiseEmoji = "👤";
    break;
  case Disguise::Knight:
    disguiseEmoji = "🤺";
    break;
  case Disguise::Skull:
    disguiseEmoji = "💀";
    break;
  case Disguise::Troll:
    disguiseEmoji = "🧌";
    break;
  case Disguise::Viking:
    disguiseEmoji = "🛡️";
    break;
  case Disguise::Wizard:
    disguiseEmoji = "🧙";
    break;
  default:
    disguiseEmoji = "?";
    break;
  }

  // Mostramos emoji + nombre legible del disfraz
  viewDisguiseLabel->setText(
      QString("%1 %2")
          .arg(disguiseEmoji)
          .arg(disguiseToString(currentDisguise)));
}

// Configura la barra de menús y conecta acciones
void GuiMainWindow::setupMenus()
{
  // sidebar → slots

  connect(sidebar, &Sidebar::solveRequested, this, [&]() { // SLOT: mostrar solución
    SoundManager::instance().playSfx(Sfx::Accept);
    if (autoSolving || gameOver || battery <= 0 || !grid || !currentCell)
    {
      // Si ya está auto-solucionando, o el juego ha terminado, no hacemos nada
      return;
    }
    cancelAutoSolve();
    showSolution();
  });
  connect(sidebar, &Sidebar::restartRequested, this, [&]() { // SLOT: reiniciar nivel
    cancelAutoSolve();
    SoundManager::instance().playSfx(Sfx::Accept);
    resetLevel();
  });
  connect(sidebar, &Sidebar::loadRequested, this, [&]() { // SLOT: cargar mapa
    SoundManager::instance().playSfx(Sfx::Accept);
    loadMap();
  });
  connect(sidebar, &Sidebar::resetZoomRequested, this, [&]() { // SLOT: resetear zoom
    SoundManager::instance().playSfx(Sfx::Accept);
    resetZoom();
  });
  connect(sidebar, &Sidebar::leaveRequested, this, [&]() { // SLOT: salir del juego
    cancelAutoSolve();
    SoundManager::instance().playSfx(Sfx::Cancel);
    leaveGame();
  });
}

// Configura la barra lateral con información del juego
void GuiMainWindow::setupSidebar()
{
  sidebar->setBatteryRange(battery); // Establece el rango de batería
  sidebar->setBattery(battery);      // Establece la batería actual
  sidebar->setPortrait(              // Establece el retrato del jugador
      QPixmap(QString(":/sprites/ui/pic_%1.png")
                  .arg(disguiseKey(currentDisguise))));
}

// Carga un nivel desde fichero y lo inicializa
bool GuiMainWindow::loadLevel(const QString &path)
{
  // 1) Cargar el grid desde disco
  auto *newGrid = MapLoader::loadFromFile(path);
  if (!newGrid)
  {
    // si no se cumple, avisamos y no cargamos
    SoundManager::instance().playSfx(Sfx::Alert);
    QMessageBox::warning(this, "Error", "Map does not have the correct structure.");

    return false;
  }

  // 2) Validación: debe haber exactamente UNA "start" y UNA "goal"
  int countS = 0, countG = 0;
  for (int r = 0; r < newGrid->rows; ++r)
  {
    for (int c = 0; c < newGrid->cols; ++c)
    {
      const TriangleCell *tc = newGrid->grid[r][c];
      if (tc->isStart)
        ++countS;
      if (tc->isGoal)
        ++countG;
    }
  }
  if (countS != 1 || countG != 1)
  {
    // si no se cumple, avisamos y no cargamos
    SoundManager::instance().playSfx(Sfx::Alert);
    QMessageBox::warning(
        this,
        "Invalid Map",
        QString("Map must have exactly 1 start and 1 goal.\n"
                "Found: %1 starts and %2 goals.")
            .arg(countS)
            .arg(countG));
    delete newGrid;
    return false;
  }

  // 3) Si hay un banner de fin de juego, lo ocultamos
  if (endBannerLabel)
    endBannerLabel->setVisible(false);

  // Si ya hay un banner anterior, lo quitamos
  if (endBannerItem)
  {
    scene->removeItem(endBannerItem);
    delete endBannerItem;
    endBannerItem = nullptr;
  }

  // 4) Limpiar el grid actual y la escena

  // Si hay un playerItem, lo eliminamos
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
  // Si no se encuentra la celda de inicio, usamos la primera celda
  if (!currentCell)
    currentCell = grid->grid[0][0];

  // Reiniciar estado de juego
  gameOver = false;
  autoSolving = false;
  currentDisguise = Disguise::None;
  turnCount = 0;

  // ⚠️ MUY IMPORTANTE: se necesita que el turno esté inicializado antes de resolver
  // Calculo de la ruta más óptima desde el inicio hasta la meta
  auto solution = GridSolver::solve(grid, currentCell, turnCount);
  minTurnsToGoal = solution.path.size() - 1; // -1 porque no contamos la celda de inicio

  // Inicializamos la batería con margen:
  float easyFactor = 2.0f;
  if (minTurnsToGoal > 0)
  {
    battery = minTurnsToGoal * easyFactor;
  }
  else
  {
    battery = 75; // fallback
  }

  // Ahora sí: reproducimos HUD, jugador, zoom y demás
  setupPlayer();
  resetZoom();
  view->centerOn(currentCell->tileItem);
  setupSidebar();
  updateViewStatusBar();

  return true;
}

// SLOT: abre un diálogo para elegir un mapa y lo carga
void GuiMainWindow::loadMap()
{
  if (autoSolving)
  {
    grid->resetVisited();          // Reiniciar celdas visitadas
    grid->refreshTiles(turnCount); // Refrescar tiles
    cancelAutoSolve();             // Cancelar auto-solución si está activa
  }
  QString fileName = QFileDialog::getOpenFileName(
      this, "Select Map", QCoreApplication::applicationDirPath(),
      "Map Files (*.map *.txt);;All Files (*)");
  if (fileName.isEmpty())
    return;

  if (loadLevel(fileName))
  {
    currentMapPath = fileName;
  }
}

// SLOT: reinicia el nivel actual recargando currentMapPath
void GuiMainWindow::resetLevel()
{
  if (!currentMapPath.isEmpty())
  {
    loadLevel(currentMapPath);
    view->viewport()->installEventFilter(this);
  }
}

// SLOT: mostrar solución
void GuiMainWindow::showSolution()
{
  // 0) Reiniciamos el nivel al estado inicial
  resetLevel();

  if (autoSolving || gameOver || battery <= 0 || !grid || !currentCell) // Validar posicion de inicio de la solucion
    return;

  auto solution = GridSolver::solve(grid, currentCell, turnCount); // Obtenemos la ruta optima
  const auto path = solution.path;

  if (path.isEmpty() || path.size() < 2) // validamos si el camino es muy largo, comparando con bateria , o si es muy corto o no existe.
  {
    SoundManager::instance().playSfx(Sfx::Alert);
    QMessageBox::information(this, "Solution", "Doesn't have a valid path to the goal.");
    return;
  }

  // Iniciar temporizador para medir tiempo de solución
  autoSolveTimer.start();

  autoSolving = true;                        // Activamos el modo auto-solución
  view->viewport()->removeEventFilter(this); // Desactivamos input mouse

  auto moveNext = std::make_shared<std::function<void(int)>>();

  *moveNext = [this, moveNext, path](int stepIndex) mutable
  {
    if (!autoSolving)
    {
      // Si se ha cancelado la auto-solución, salimos
      return;
    }

    if (stepIndex >= path.size())
    {
      qreal secs = autoSolveTimer.elapsed() / 1000.0;
      qDebug() << "Auto-solve finished in" << secs << "seconds";

      autoSolving = false;
      view->viewport()->installEventFilter(this);
      return;
    }

    TriangleCell *target = path[stepIndex];
    if (!target || !target->tileItem)
    {
      qreal secs = autoSolveTimer.elapsed() / 1000.0;
      qDebug() << "Auto-solve finished in" << secs << "seconds";

      autoSolving = false;
      qDebug() << "Null target or tileItem at step" << stepIndex;
      view->viewport()->installEventFilter(this);
      return;
    }

    if (!canMoveTo(target))
    {
      qreal secs = autoSolveTimer.elapsed() / 1000.0;
      qDebug() << "Auto-solve finished in" << secs << "seconds";

      autoSolving = false;
      SoundManager::instance().playSfx(Sfx::Alert);
      QMessageBox::warning(this, "Solution", "Invalid movement.");
      view->viewport()->installEventFilter(this);
      return;
    }

    if (!currentCell->isStart)
      currentCell->isVisited = true; // Marcar como visitada
    SoundManager::instance().playSfx(Sfx::Move);
    battery--;
    turnCount++;
    currentCell = target;

    QPointF destCenter = target->tileItem->pos() + QPointF(TILE_SIDE / 2, TILE_SIDE * std::sqrt(3.0f) / 4.0f);
    QPointF delta = destCenter - player->pos();
    PlayerItem::Direction dir =
        qAbs(delta.x()) > qAbs(delta.y())
            ? (delta.x() > 0 ? PlayerItem::Right : PlayerItem::Left)
            : (delta.y() > 0 ? PlayerItem::Down : PlayerItem::Up);

    player->walkTo(destCenter.x(), destCenter.y(), 300, dir);
    view->animateCenterOn(destCenter, 300); // animación de cámara para centrar en la celda
    grid->refreshTiles(turnCount);
    sidebar->setBattery(battery);
    updateViewStatusBar();

    const bool gotDisguise = target->givesDisguise != Disguise::None;
    Disguise newDisguise = target->givesDisguise;

    QTimer::singleShot(300, this, [=]() mutable { // Delay entre cada movimiento
      if (gotDisguise)
      {
        SoundManager::instance().playSfx(Sfx::GrabDisguise);
        currentDisguise = newDisguise;
        currentCell->givesDisguise = Disguise::None;
        updatePlayerSprite();
        sidebar->setPortrait(QPixmap(QString(":/sprites/ui/pic_%1.png").arg(disguiseKey(currentDisguise))));
      }

      if (currentCell->isGoal)
      { // verificamos si estamos en destino
        qreal secs = autoSolveTimer.elapsed() / 1000.0;
        qDebug() << "Auto-solve finished in" << secs << "seconds";

        SoundManager::instance().playBlockingSfx(Sfx::Win);
        gameOver = true;
        showEndBanner(true);
        return;
      }
      else if (battery == 0)
      {
        qreal secs = autoSolveTimer.elapsed() / 1000.0;
        qDebug() << "Auto-solve finished in" << secs << "seconds";

        SoundManager::instance().playBlockingSfx(Sfx::GameOver);
        gameOver = true;
        showEndBanner(false);
        return;
      }

      QTimer::singleShot(50, this, [=]()
                         {
                           (*moveNext)(stepIndex + 1); // Incrementamos el indice
                         });
    });
  };

  (*moveNext)(1);
}

// SLOT: resetea el zoom de la vista al estado original
void GuiMainWindow::resetZoom()
{
  if (view)
  {
    view->resetTransform();
    view->centerOn(currentCell->tileItem);
  }
}

// SLOT: Comprueba si se puede mover a una celda destino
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
  if ((!evenTurn && dest->wallOnEven) || (evenTurn && dest->wallOnOdd))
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

// SLOT: Muestra el banner de fin de juego (victoria o derrota)
bool GuiMainWindow::eventFilter(QObject *obj, QEvent *ev)
{
  if (obj == view->viewport() && ev->type() == QEvent::Resize) // Reposicionar banner al redimensionar
  {
    repositionBanner();
  }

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
            // 0) Sonido de movimiento
            SoundManager::instance().playSfx(Sfx::Move);

            // 1) Consumimos un paso de batería
            battery--;
            sidebar->setBattery(battery);

            // 2) Miramos si hay un disfraz aquí, pero NO lo aplicamos aún:
            bool willGetDisguise = (tc->givesDisguise != Disguise::None);
            Disguise pending = tc->givesDisguise;

            // 3) Incrementamos turno y actualizamos HUD
            turnCount++;
            updateViewStatusBar();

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
                    // 1) Reproducir sonido de recogida de disfraz
                    SoundManager::instance().playSfx(Sfx::GrabDisguise);

                    // 2) Refrescar tiles (el bloque ahora ya no “da” disfraz)
                    grid->refreshTiles(turnCount);

                    // 3) Actualizar sprite del jugador
                    updatePlayerSprite();

                    // 4) Actualizar retrato en el sidebar
                    sidebar->setPortrait(
                        QPixmap(
                            QString(":/sprites/ui/pic_%1.png")
                                .arg(disguiseKey(currentDisguise))));

                    // 5) Actualizar título y statusbar
                    updateViewStatusBar();
                  });
            }

            // Actualizar la celda nueva celda actual
            currentCell = tc;

            // 7) Detección de meta / batería cero
            if (tc->isGoal)
            {
              // Reproducir sonido de victoria
              SoundManager::instance().playBlockingSfx(Sfx::Win);
              gameOver = true;
              showEndBanner(true);
            }
            else if (battery == 0)
            {
              // Reproducir sonido de game over
              SoundManager::instance().playBlockingSfx(Sfx::GameOver);
              gameOver = true;
              showEndBanner(false);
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

// SLOT: Crea el PlayerItem la primera vez o tras resetear nivel
void GuiMainWindow::setupPlayer()
{
  // Si ya hay un playerItem, lo eliminamos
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

  // 2) Posicionamos el PlayerItem en el centro de la celda actual
  player->setPos(center);
  player->setZValue(1);
  scene->addItem(player);
}

// SLOT: Actualiza solo los sprites del jugador (sin recrear el item ni cambiar posición)
void GuiMainWindow::updatePlayerSprite()
{
  if (!player)
    return;

  player->loadSprites(disguiseKey(currentDisguise));
  // Opcional: ajusta su pixmap actual a la pose idle
  player->setPixmap(
      AssetManager::characterFrames(disguiseKey(currentDisguise) + "_iddle")[0]);
}

// SLOT: Muestra el banner de fin de juego (victoria o derrota)
void GuiMainWindow::showEndBanner(bool victory)
{
  // 1) elige recurso
  const char *res = victory
                        ? ":/sprites/ui/msg_win.png"
                        : ":/sprites/ui/msg_lose.png";
  QPixmap pix(res);

  // 2) cámbialo en el label
  endBannerLabel->setPixmap(pix);
  endBannerLabel->setFixedSize(pix.size());
  endBannerLabel->setVisible(true);

  // 3) y posiciónalo
  repositionBanner();
}

// SLOT: Reposiciona el banner de fin de juego al centro del viewport
void GuiMainWindow::repositionBanner()
{
  if (!endBannerLabel->isVisible())
    return;
  const QSize pw = endBannerLabel->size();   // 325×120
  const QSize vw = view->viewport()->size(); // tamaño actual de la ventana de escena
  // centrar en viewport
  endBannerLabel->move((vw.width() - pw.width()) / 2,
                       (vw.height() - pw.height()) / 2);
}

// SLOT: Reinicia completamente la partida
void GuiMainWindow::resetGame()
{
  // Volver a cargar TODO desde el mapa por defecto
  currentMapPath = defaultMapPath;
  loadLevel(defaultMapPath);
}

// SLOT: Sale del juego y vuelve al menú principal
void GuiMainWindow::leaveGame()
{
  // Reinicia completamente la partida
  resetGame();
  // Emite la señal para que el QStackedWidget vuelva al índice 0
  emit backToMenuRequested();
}

// SLOT: Cancela la auto-solución si está en curso
void GuiMainWindow::cancelAutoSolve()
{
  if (!autoSolving)
    return;
  autoSolving = false;
  // Reinstala el eventFilter para volver a aceptar clics normales
  view->viewport()->installEventFilter(this);
}