#include "StartScreen.h"
#include "SoundManager.h"
#include <QVBoxLayout>
#include <QPalette>
#include <QIcon>

StartScreen::StartScreen(QWidget *parent)
  : QWidget(parent)
{
  // — Preparamos el sonido de “Accept”
  SoundManager &soundManager = SoundManager::instance();
  
  // fondo oscuro
  setAutoFillBackground(true);
  QPalette pal = palette();
  pal.setColor(QPalette::Window, QColor("#38170f"));
  setPalette(pal);

  // layout vertical centrado
  auto *lay = new QVBoxLayout(this);
  lay->setContentsMargins(0,0,0,0);
  lay->setSpacing(16);
  lay->addStretch();

  // — Logo —
  auto *logo = new QLabel(this);
  logo->setPixmap(QPixmap(":/sprites/ui/logo.png"));
  logo->setAlignment(Qt::AlignCenter);
  lay->addWidget(logo, /*stretch=*/0, Qt::AlignHCenter);

  lay->addSpacing(24);

  // — Botón Play —
  auto *btnPlay = new QPushButton(this);
  btnPlay->setIcon(QIcon(":/sprites/ui/btn_play.png"));
  btnPlay->setIconSize(QSize(234,46));
  btnPlay->setFixedSize(234,46);
  btnPlay->setFlat(true);
  // 1) primero el sonido
  // 2) luego la señal de navegación
  connect(btnPlay, &QPushButton::clicked, this, [&]() {
      soundManager.playSfx(Sfx::Accept);
      emit playRequested();
  });


  lay->addWidget(btnPlay, 0, Qt::AlignHCenter);

  // — Botón Map Editor —
  auto *btnEditor = new QPushButton(this);
  btnEditor->setIcon(QIcon(":/sprites/ui/btn_map_editor.png"));
  btnEditor->setIconSize(QSize(234,46));
  btnEditor->setFixedSize(234,46);
  btnEditor->setFlat(true);
  // 1) primero el sonido
  // 2) luego la señal de navegación
  connect(btnEditor, &QPushButton::clicked, this, [&]() {
    soundManager.playSfx(Sfx::Accept);
    emit mapEditorRequested();
  });
  lay->addWidget(btnEditor, 0, Qt::AlignHCenter);

  lay->addStretch();
}
