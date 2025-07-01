#include "Sidebar.h"
#include <QVBoxLayout>
#include <QIcon>
#include <QPalette>
#include <QtMath>

Sidebar::Sidebar(QWidget *parent)
    : QWidget(parent),
      portrait_(new QLabel),
      batteryBar_(new BatteryWidget),
      btnSolve_(new QPushButton),
      btnRestart_(new QPushButton),
      btnLoad_(new QPushButton),
      btnResetZoom_(new QPushButton),
      btnLeave_(new QPushButton)
{
  // — 0) Fondo igual que la vista principal
  setAutoFillBackground(true);
  QPalette pal = palette();
  pal.setColor(QPalette::Window, QColor("#38170f"));
  setPalette(pal);

  // — 1) Retrato (106×106 px originales)
  const int PORTRAIT_SIZE = 106;
  portrait_->setFixedSize(PORTRAIT_SIZE, PORTRAIT_SIZE);
  portrait_->setAlignment(Qt::AlignCenter);

  // 2) BatteryWidget en 234×46 (display size)
  batteryBar_->setFixedSize(234, 46);

  // — 3) Botones (234×46 px, ya en “display size”)
  auto makeBtn = [&](QPushButton *b, const QString &img)
  {
    b->setFixedSize(234, 46);
    b->setIcon(QIcon(":/sprites/ui/" + img));
    b->setIconSize(QSize(234, 46));
    b->setFlat(true);
  };
  makeBtn(btnSolve_, "btn_solve.png");
  makeBtn(btnRestart_, "btn_restart.png");
  makeBtn(btnLoad_, "btn_load.png");
  makeBtn(btnResetZoom_, "btn_reset_zoom.png");
  makeBtn(btnLeave_, "btn_leave.png");

  // — 4) Layout vertical con widget intermedio centrado
  auto *mainLay = new QVBoxLayout(this);
  mainLay->setContentsMargins(12, 12, 12, 12);
  mainLay->setSpacing(0);
  mainLay->addStretch(); // empuja todo hacia el centro vertical

  QWidget *group = new QWidget(this);
  auto *gLay = new QVBoxLayout(group);
  gLay->setContentsMargins(0, 0, 0, 0);
  gLay->setSpacing(12);

  gLay->addWidget(portrait_, 0, Qt::AlignHCenter);
  gLay->addWidget(batteryBar_, 0, Qt::AlignHCenter);
  gLay->addSpacing(16);
  gLay->addWidget(btnSolve_, 0, Qt::AlignHCenter);
  gLay->addWidget(btnRestart_, 0, Qt::AlignHCenter);
  gLay->addWidget(btnLoad_, 0, Qt::AlignHCenter);
  gLay->addWidget(btnResetZoom_, 0, Qt::AlignHCenter);
  gLay->addWidget(btnLeave_, 0, Qt::AlignHCenter);

  mainLay->addWidget(group);
  mainLay->addStretch(); // empuja hacia arriba y centra vertical

  // — 5) Conexiones
  connect(btnSolve_, &QPushButton::clicked, this, &Sidebar::solveRequested);
  connect(btnRestart_, &QPushButton::clicked, this, &Sidebar::restartRequested);
  connect(btnLoad_, &QPushButton::clicked, this, &Sidebar::loadRequested);
  connect(btnResetZoom_, &QPushButton::clicked, this, &Sidebar::resetZoomRequested);
  connect(btnLeave_, &QPushButton::clicked, this, &Sidebar::leaveRequested);
}

// Establece el retrato del personaje
void Sidebar::setPortrait(const QPixmap &pm)
{
  if (pm.isNull())
    return;
  portrait_->setPixmap(pm.scaled(
      portrait_->size(),
      Qt::KeepAspectRatio,
      Qt::SmoothTransformation));
}

// Actualiza la barra de batería con un valor entre 0 y 100
void Sidebar::setBattery(int value)
{
  batteryBar_->setValue(value);
}

// Establece el rango de la batería, asegurando que el valor máximo sea al menos 1
// y calculando un umbral de advertencia del 20% del valor máximo
void Sidebar::setBatteryRange(int maxValue)
{
  // aseguramos que maxValue sea al menos 1
  maxValue = qMax(1, maxValue);

  // fijamos el rango
  batteryBar_->setRange(0, maxValue);

  // calculamos el 20% del máximo y lo usamos como umbral
  int warnThreshold = qRound(maxValue * 0.2);
  batteryBar_->setWarningThreshold(warnThreshold);
}
