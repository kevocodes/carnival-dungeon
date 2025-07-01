#include "StartScreen.h"
#include "SoundManager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPalette>
#include <QIcon>
#include <QResizeEvent>

StartScreen::StartScreen(QWidget *parent)
  : QWidget(parent),
    btnMute_(new QPushButton(this))
{
  auto &sound = SoundManager::instance();

  // — Estilos básicos —
  setAutoFillBackground(true);
  QPalette pal = palette();
  pal.setColor(QPalette::Window, QColor("#38170f"));
  setPalette(pal);

  // — Botón Mute en la esquina superior derecha —
  btnMute_->setFlat(true);
  btnMute_->setFocusPolicy(Qt::NoFocus);
  btnMute_->setStyleSheet("border: none;");
  btnMute_->setIconSize(QSize(40, 40));
  btnMute_->setFixedSize(40,40);
  btnMute_->setParent(this);
  btnMute_->raise();
  auto updateIcon = [&]() {
    const char *ico = sound.isMuted()
      ? ":/sprites/ui/btn_mute_off.png"
      : ":/sprites/ui/btn_mute_on.png";
    btnMute_->setIcon(QIcon(ico));
  };
  updateIcon();
  connect(btnMute_, &QPushButton::clicked,
          this, &StartScreen::onToggleMute);

  // — Layout principal —
  auto *mainLay = new QVBoxLayout(this);
  mainLay->setContentsMargins(0,0,0,0);
  mainLay->setSpacing(16);
  
  mainLay->addStretch();

  // — Logo —
  auto *logo = new QLabel(this);
  logo->setPixmap(QPixmap(":/sprites/ui/logo.png"));
  logo->setAlignment(Qt::AlignCenter);
  mainLay->addWidget(logo, 0, Qt::AlignHCenter);

  mainLay->addSpacing(24);

  // — Botón Play —
  auto *btnPlay = new QPushButton(this);
  btnPlay->setFlat(true);
  btnPlay->setIcon(QIcon(":/sprites/ui/btn_play.png"));
  btnPlay->setIconSize(QSize(234,46));
  btnPlay->setFixedSize(234,46);
  connect(btnPlay, &QPushButton::clicked, this, [&,updateIcon]() {
    sound.playSfx(Sfx::Accept);
    emit playRequested();
  });
  mainLay->addWidget(btnPlay, 0, Qt::AlignHCenter);

  // — Botón Map Editor —
  auto *btnEditor = new QPushButton(this);
  btnEditor->setFlat(true);
  btnEditor->setIcon(QIcon(":/sprites/ui/btn_map_editor.png"));
  btnEditor->setIconSize(QSize(234,46));
  btnEditor->setFixedSize(234,46);
  connect(btnEditor, &QPushButton::clicked, this, [&,updateIcon]() {
    sound.playSfx(Sfx::Accept);
    emit mapEditorRequested();
  });
  mainLay->addWidget(btnEditor, 0, Qt::AlignHCenter);

  mainLay->addStretch();
}

void StartScreen::onToggleMute()
{
  auto &sound = SoundManager::instance();
  sound.toggleMute();

  // actualiza el icono
  const char *ico = sound.isMuted()
    ? ":/sprites/ui/btn_mute_off.png"
    : ":/sprites/ui/btn_mute_on.png";
  btnMute_->setIcon(QIcon(ico));
}

// Redimensiona el botón Mute al cambiar el tamaño de la ventana
void StartScreen::resizeEvent(QResizeEvent *ev)
{
  QWidget::resizeEvent(ev);
  int x = width()  - btnMute_->width()  - 8;
  int y = 8;
  btnMute_->move(x, y);
}