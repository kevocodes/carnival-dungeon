#include "MapEditor.h"
#include "MapLoader.h"
#include "AssetManager.h"
#include "TriangleCell.h"
#include "SoundManager.h"

#include <QHBoxLayout>
#include <QGroupBox>
#include <QGridLayout>
#include <QToolButton>
#include <QLabel>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QMessageBox>
#include <QGraphicsItem>
#include <cmath>

static constexpr char TOOLBTN_QSS[] = R"(
QToolButton {
  background: transparent;
  border: 2px solid transparent;
  padding: 2px;
}
QToolButton:hover {
  background-color: rgba(255,255,255,0.1);
}
QToolButton:checked {
  border: 2px solid #E69C49;
  border-radius: 3px;
}
)";

static constexpr char GROUPBOX_QSS[] = R"(
QGroupBox {
  color: #EEE;
  font-weight: bold;
  border: none;
  margin-top: 8px;
}
QGroupBox::title {
  subcontrol-origin: margin;
  left: 0;
  padding: 0 4px;
}
)";

static constexpr char BUTTON_QSS[] = R"(
QPushButton {
  background-color: #E69C49;
  color: white;
  border: none;
  border-radius: 4px;
  padding: 6px 12px;
  font-weight: bold;
}
QPushButton:hover {
  background-color: #F1A160;
}
QPushButton:pressed {
  background-color: #C2813A;
}
)";

static constexpr char SPIN_QSS[] = R"(
QSpinBox {
  background-color: #2F1F17;
  color: #DDD;
  border: 1px solid #38170f;
  border-radius: 3px;
  padding: 2px 4px;
}
)";

MapEditor::MapEditor(QWidget *parent)
    : QWidget(parent),
      grid_(nullptr),
      currentBrush_(B_Base)
{

  // — Columna de controles —
  ctrlLayout_ = new QVBoxLayout;
  spinSize_ = new QSpinBox;
  spinSize_->setRange(2, MAX_MAP_SIZE);
  spinSize_->setValue(10);

  ctrlLayout_->addStretch();

  btnNew_ = new QPushButton("New Map");
  btnSave_ = new QPushButton("Save Level");
  btnLoad_ = new QPushButton("Load Level");
  btnResetZoom_ = new QPushButton("Reset Zoom");
  btnBack_ = new QPushButton("Back to Menu");

  // Estilizar el QLabel de “Map Size:”
  auto *lblSize_ = new QLabel("Map Size:");
  lblSize_->setStyleSheet("color: #EEE; font-weight: bold;");

  ctrlLayout_->addWidget(lblSize_);
  ctrlLayout_->addWidget(spinSize_);
  ctrlLayout_->addWidget(btnNew_);
  ctrlLayout_->addSpacing(20);
  ctrlLayout_->addWidget(btnSave_);
  ctrlLayout_->addWidget(btnLoad_);
  ctrlLayout_->addWidget(btnResetZoom_);
  ctrlLayout_->addWidget(btnBack_);

  ctrlLayout_->addSpacing(30);

  // — Paleta de brushes —
  paletteGroup_ = new QButtonGroup(this);
  buildPalette();

  if (auto *baseBtn = paletteGroup_->button(int(B_Base)))
  {
    baseBtn->setChecked(true);
  }

  ctrlLayout_->addStretch();

  // — Escena y vista —
  scene_ = new QGraphicsScene(this);
  view_ = new ZoomableView(scene_, this);

  // Pintar el fondo de la vista con marrón #38170f
  view_->setBackgroundBrush(QBrush(QColor("#38170f")));

  // Mismos hints que GuiMainWindow
  view_->setRenderHint(QPainter::Antialiasing, false);
  view_->setRenderHint(QPainter::SmoothPixmapTransform, false);
  view_->viewport()->installEventFilter(this);

  // — Layout principal —
  auto *h = new QHBoxLayout(this);
  h->addLayout(ctrlLayout_, 0);
  h->addWidget(view_, 1);

  // — Conexiones —
  connect(btnNew_, &QPushButton::clicked, this, [&]() { // Reiniciar el editor
    SoundManager::instance().playSfx(Sfx::Accept);
    newMap();
  });
  connect(btnSave_, &QPushButton::clicked, this, [&]() { // Guardar el nivel
    saveLevel();
  });
  connect(btnLoad_, &QPushButton::clicked, this, [&]() { // Cargar un nivel
    SoundManager::instance().playSfx(Sfx::Accept);
    loadLevel();
  });
  connect(btnResetZoom_, &QPushButton::clicked, view_, [&]() { // Reiniciar zoom
    SoundManager::instance().playSfx(Sfx::Accept);
    view_->resetTransform();
  });
  connect(btnBack_, &QPushButton::clicked, this, [&]() { // Volver al menú principal
    SoundManager::instance().playSfx(Sfx::Cancel);
    emit backToMenuRequested();
  });
  connect(paletteGroup_, QOverload<int>::of(&QButtonGroup::idClicked), this, [&](int id) { // Seleccionar un brush
    selectBrush(id);
    SoundManager::instance().playSfx(Sfx::Select);
  });

  // — Generar mapa inicial —
  newMap();

  // fondo marrón
  setAutoFillBackground(true);
  QPalette pal = palette();
  pal.setColor(QPalette::Window, QColor("#38170f"));
  setPalette(pal);

  // estilo general de botones y spinbox
  btnNew_->setStyleSheet(BUTTON_QSS);
  btnSave_->setStyleSheet(BUTTON_QSS);
  btnLoad_->setStyleSheet(BUTTON_QSS);
  btnResetZoom_->setStyleSheet(BUTTON_QSS);
  btnBack_->setStyleSheet(BUTTON_QSS);
  spinSize_->setStyleSheet(SPIN_QSS);
}

// Construir paleta de brushes
void MapEditor::buildPalette()
{
  // Crear grupos de botones para los brushes
  auto *grpS = new QGroupBox("Structural Cells"); // Grupo para celdas estructurales
  grpS->setStyleSheet(GROUPBOX_QSS);
  auto *layS = new QHBoxLayout(grpS);
  auto *grpD = new QGroupBox("Disguise Cells"); // Grupo para celdas de disfraz
  grpD->setStyleSheet(GROUPBOX_QSS);
  // creamos un grid con, por ejemplo, 5 columnas
  auto *layD = new QGridLayout(grpD);
  layD->setContentsMargins(8, 8, 8, 8);
  layD->setSpacing(12);

  const int COLUMNS = 5;
  int idx = 0;
  auto addBtnGrid = [&](Brush b, const QString &key, const QString &tip)
  {
    QToolButton *btn = new QToolButton;
    btn->setIcon(QIcon(AssetManager::tilePixmap(key)));
    btn->setIconSize(QSize(32, 32)); // tal vez un poco más pequeño
    btn->setCheckable(true);
    btn->setToolTip(tip);
    btn->setStyleSheet(TOOLBTN_QSS);
    paletteGroup_->addButton(btn, int(b));
    int row = idx / COLUMNS;
    int col = idx % COLUMNS;
    layD->addWidget(btn, row, col);
    ++idx;
  };

  auto addBtn = [&](QHBoxLayout *lay, Brush b, const QString &key, const QString &tip)
  {
    QToolButton *btn = new QToolButton;
    btn->setIcon(QIcon(AssetManager::tilePixmap(key)));
    btn->setIconSize(QSize(32, 32));
    btn->setCheckable(true);
    btn->setToolTip(tip);
    btn->setStyleSheet(TOOLBTN_QSS);
    paletteGroup_->addButton(btn, int(b));
    lay->addWidget(btn);
  };

  // Structural
  addBtn(layS, B_Start, "start_up", "Map start cell");
  addBtn(layS, B_Goal, "goal_up", "Map goal cell");
  addBtn(layS, B_Base, "base_cell_up", "Base cell (free)");
  addBtn(layS, B_Wall, "wall_up", "Wall (blocks movement)");
  addBtn(layS, B_ChangingWall, "changing_wall_up", "Changing wall (even turns)");
  addBtn(layS, B_InactiveChangingWall, "changing_wall_inactive_up", "Changing wall (odd turns)");
  // Disguise
  addBtnGrid(D_GiveKnight, "give_knight_up", "Gives knight disguise");
  addBtnGrid(D_GiveSkull, "give_skull_up", "Gives skull disguise");
  addBtnGrid(D_GiveTroll, "give_troll_up", "Gives troll disguise");
  addBtnGrid(D_GiveViking, "give_viking_up", "Gives viking disguise");
  addBtnGrid(D_GiveWizard, "give_wizard_up", "Gives wizard disguise");
  addBtnGrid(D_ReqKnight, "requires_knight_up", "Requires knight disguise");
  addBtnGrid(D_ReqSkull, "requires_skull_up", "Requires skull disguise");
  addBtnGrid(D_ReqTroll, "requires_troll_up", "Requires troll disguise");
  addBtnGrid(D_ReqViking, "requires_viking_up", "Requires viking disguise");
  addBtnGrid(D_ReqWizard, "requires_wizard_up", "Requires wizard disguise");

  ctrlLayout_->addWidget(grpS);
  ctrlLayout_->addWidget(grpD);
}

// Crear un nuevo mapa con el tamaño especificado
void MapEditor::newMap()
{
  // primero, seleccionamos visualmente el Base Brush:
  if (auto *baseBtn = paletteGroup_->button(int(B_Base)))
  {
    baseBtn->setChecked(true);
  }

  currentBrush_ = B_Base;

  // Si ya hay un grid, lo eliminamos
  if (grid_)
  {
    delete grid_;
    grid_ = nullptr;
  }

  // Limpiar la escena y crear un nuevo grid
  scene_->clear();
  int N = spinSize_->value();
  grid_ = new TriangularGrid(N, N);
  grid_->addToScene(scene_, 50.0f);
  centerScene();
}

// Seleccionar un brush por su ID
void MapEditor::selectBrush(int id)
{
  currentBrush_ = Brush(id);
}

// Event filter para manejar clicks en el viewport
bool MapEditor::eventFilter(QObject *obj, QEvent *ev)
{
  if (obj == view_->viewport() && ev->type() == QEvent::MouseButtonPress)
  {
    // Si está en pan mode, que QGraphicsView lo maneje (no editemos)
    if (view_->dragMode() == QGraphicsView::ScrollHandDrag)
      return false;

    // Si no, procesamos el click
    auto *me = static_cast<QMouseEvent *>(ev);
    QPointF scenePt = view_->mapToScene(me->pos());
    onViewportClick(scenePt);
    return true;
  }
  return QWidget::eventFilter(obj, ev);
}

// Manejar clicks en el viewport
void MapEditor::onViewportClick(const QPointF &scenePt)
{
  // Igual que en GuiMainWindow: recorremos items en esa posición
  auto hits = scene_->items(scenePt);
  for (QGraphicsItem *it : hits)
  {
    for (int r = 0; r < grid_->rows; ++r)
    {
      for (int c = 0; c < grid_->cols; ++c)
      {
        TriangleCell *tc = grid_->grid[r][c];
        if (tc->tileItem == it)
        {
          SoundManager::instance().playSfx(Sfx::Put);
          applyBrushToCell(tc);
          grid_->refreshTiles(0);
          return;
        }
      }
    }
  }
}

// Aplicar el brush actual a la celda seleccionada
void MapEditor::applyBrushToCell(TriangleCell *tc)
{
  // Si estamos pintando START o GOAL, primero despejamos el anterior
  if (currentBrush_ == B_Start)
  {
    // buscamos cualquier otra celda con isStart y la limpiamos
    for (int r = 0; r < grid_->rows; ++r)
      for (int c = 0; c < grid_->cols; ++c)
        if (grid_->grid[r][c]->isStart)
          grid_->grid[r][c]->isStart = false;
  }
  else if (currentBrush_ == B_Goal)
  {
    // mismo para la meta
    for (int r = 0; r < grid_->rows; ++r)
      for (int c = 0; c < grid_->cols; ++c)
        if (grid_->grid[r][c]->isGoal)
          grid_->grid[r][c]->isGoal = false;
  }

  // Reset
  tc->isWall = tc->isGoal = tc->isStart = false;
  tc->givesDisguise = tc->requiredDisguise = Disguise::None;
  tc->wallOnEven = tc->wallOnOdd = false;
  // Apply
  switch (currentBrush_)
  {
  case B_Start:
    tc->isStart = true;
    break;
  case B_Goal:
    tc->isGoal = true;
    break;
  case B_Wall:
    tc->isWall = true;
    break;
  case B_ChangingWall:
    tc->wallOnEven = true;
    break;
  case B_InactiveChangingWall:
    tc->wallOnOdd = true;
    break;
  case D_GiveKnight:
    tc->givesDisguise = Disguise::Knight;
    break;
  case D_GiveSkull:
    tc->givesDisguise = Disguise::Skull;
    break;
  case D_GiveTroll:
    tc->givesDisguise = Disguise::Troll;
    break;
  case D_GiveViking:
    tc->givesDisguise = Disguise::Viking;
    break;
  case D_GiveWizard:
    tc->givesDisguise = Disguise::Wizard;
  case D_ReqKnight:
    tc->requiredDisguise = Disguise::Knight;
    break;
  case D_ReqSkull:
    tc->requiredDisguise = Disguise::Skull;
    break;
  case D_ReqTroll:
    tc->requiredDisguise = Disguise::Troll;
    break;
  case D_ReqViking:
    tc->requiredDisguise = Disguise::Viking;
    break;
  case D_ReqWizard:
    tc->requiredDisguise = Disguise::Wizard;
    break;
  case B_Base:
  default:
    break;
  }
}

// Guardar el nivel actual en un archivo
void MapEditor::saveLevel()
{
  // 1) Validar que haya exactamente una START y una GOAL
  int countS = 0, countG = 0;
  for (int r = 0; r < grid_->rows; ++r)
  {
    for (int c = 0; c < grid_->cols; ++c)
    {
      const auto *tc = grid_->grid[r][c];
      if (tc->isStart)
        ++countS;
      if (tc->isGoal)
        ++countG;
    }
  }
  if (countS != 1 || countG != 1)
  {
    SoundManager::instance().playSfx(Sfx::Alert);
    QMessageBox::warning(
        this,
        "Invalid map",
        QString("Map must have exactly 1 start and 1 goal tile.\n"
                "Currently: %3 start, %4 goal.")
            .arg(1)
            .arg(1)
            .arg(countS)
            .arg(countG));
    return;
  }

  SoundManager::instance().playSfx(Sfx::Accept);
  // Abrir diálogo de guardado
  QString fn = QFileDialog::getSaveFileName(
      this,
      "Save Map",
      QDir::homePath(),
      "Map Files (*.map)");
  if (fn.isEmpty())
    return;

  // Si el usuario no escribió “.map”, añádelo automáticamente
  if (!fn.endsWith(".map", Qt::CaseInsensitive))
  {
    fn += ".map";
  }

  // Ahora fn acaba en .map sí o sí
  QFile f(fn);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Text))
  {
    SoundManager::instance().playSfx(Sfx::Alert);
    QMessageBox::warning(this, "Error", "Cannot open file for writing");
    return;
  }

  QTextStream out(&f);

  for (int r = 0; r < grid_->rows; ++r)
  {
    for (int c = 0; c < grid_->cols; ++c)
    {
      const auto *tc = grid_->grid[r][c];
      QChar ch = '.';
      if (tc->isWall)
        ch = '#';
      else if (tc->isStart)
        ch = 'S';
      else if (tc->isGoal)
        ch = 'G';
      else if (tc->givesDisguise == Disguise::Knight)
        ch = 'K';
      else if (tc->givesDisguise == Disguise::Skull)
        ch = 'L';
      else if (tc->givesDisguise == Disguise::Troll)
        ch = 'T';
      else if (tc->givesDisguise == Disguise::Viking)
        ch = 'V';
      else if (tc->givesDisguise == Disguise::Wizard)
        ch = 'W';
      else if (tc->requiredDisguise == Disguise::Knight)
        ch = 'k';
      else if (tc->requiredDisguise == Disguise::Skull)
        ch = 'l';
      else if (tc->requiredDisguise == Disguise::Troll)
        ch = 't';
      else if (tc->requiredDisguise == Disguise::Viking)
        ch = 'v';
      else if (tc->requiredDisguise == Disguise::Wizard)
        ch = 'w';
      else if (tc->wallOnEven)
        ch = 'E';
      else if (tc->wallOnOdd)
        ch = 'O';
      out << ch;
    }
    out << "\n";
  }
}

// Cargar un nivel desde un archivo
void MapEditor::loadLevel()
{
  QString fn = QFileDialog::getOpenFileName(this, "Load Map", QDir::homePath(), "Map Files (*.map)");
  if (fn.isEmpty())
    return;
  TriangularGrid *newGrid = MapLoader::loadFromFile(fn);
  if (!newGrid)
  {
    SoundManager::instance().playSfx(Sfx::Alert);
    QMessageBox::warning(this, "Error", "Cannot load map file because the format is invalid or the file is corrupted.");
    return;
  }

  delete grid_;
  grid_ = newGrid;
  scene_->clear();
  grid_->addToScene(scene_, 50.0f);
  centerScene();
}

// Centrar la escena en el área ocupada por los items
void MapEditor::centerScene()
{
  QRectF bounds = scene_->itemsBoundingRect();
  scene_->setSceneRect(bounds);
  view_->resetTransform();
  view_->centerOn(bounds.center());
}

// Reiniciar el editor
void MapEditor::resetEditor()
{
  // 1) Vuelve el tamaño al valor por defecto
  static constexpr int DEFAULT_SIZE = 10;
  spinSize_->setValue(DEFAULT_SIZE);

  // 2) Limpia cualquier brush seleccionado
  currentBrush_ = B_Base;
  for (auto *btn : paletteGroup_->buttons())
  {
    btn->setChecked(false);
  }

  // 3) Y vuelve a generar el mapa limpio
  newMap();
}

// Manejar el evento de clic en el botón "Atrás"
void MapEditor::onBackClicked()
{
  // 1) Reset completo del editor
  spinSize_->setValue(10);
  newMap();
  currentBrush_ = B_Base;

  // primero, seleccionamos visualmente el Base Brush:
  if (auto *baseBtn = paletteGroup_->button(int(B_Base)))
  {
    baseBtn->setChecked(true);
  }
  currentBrush_ = B_Base;

  // 3) Emitimos la señal para volver al menú
  emit backToMenuRequested();
}
