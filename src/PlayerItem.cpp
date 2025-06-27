#include "PlayerItem.h"
#include "AssetManager.h"
#include "ScaleConfig.h"

#include <QDebug>

static constexpr int  IDLE_RETURN_MS = 2000;  // milisegundos hasta volver a idle

PlayerItem::PlayerItem(QGraphicsItem* parent)
  : QObject(nullptr),
    QGraphicsPixmapItem(parent),
    _moveAnim    (new QPropertyAnimation(this, "pos")),
    _frameTimer  (new QTimer(this)),
    _idleTimer   (new QTimer(this)),
    _curFrame    (0),
    _currentDir  (Down)
{
  // 1) cada vez que expire _frameTimer, cambiamos frame
  _frameTimer->setInterval(100);
  connect(_frameTimer, &QTimer::timeout, this, &PlayerItem::onFrameTimeout);

  // 2) cuando termine el movimiento, paramos la anim y dejamos el último frame
  connect(_moveAnim, &QPropertyAnimation::finished, this, &PlayerItem::onMoveFinished);

  // 3) tras un retardo, volvemos a idle
  _idleTimer->setSingleShot(true);
  connect(_idleTimer, &QTimer::timeout, this, &PlayerItem::onIdleTimeout);
}


void PlayerItem::loadSprites(const QString& baseName)
{
  _currentBase = baseName;

  // — idle frame —
  auto &idleFrames = AssetManager::characterFrames(baseName + "_iddle");
  if (idleFrames.isEmpty()) {
    qWarning() << "No idle frames for" << baseName;
    return;
  }
  _idlePixmap = idleFrames[0];
  setPixmap(_idlePixmap);

  // — pivote en el centro del PNG original —
  const QPixmap &pm = pixmap();
  setOffset(-pm.width() * 0.5, -pm.height() * 0.5);

  // — aplica la escala uniforme —
  setScale(PLAYER_SCALE);

  // — carga los demás frames (walk_down, walk_left, …) —
  auto loadDir = [&](Direction d, const QString& dir){
    _frames[d] = AssetManager::characterFrames(baseName + "_walk_" + dir);
  };
  loadDir(Down,  "down");
  loadDir(Left,  "left");
  loadDir(Right, "right");
  loadDir(Up,    "up");
}


void PlayerItem::walkTo(qreal x, qreal y, int duration, Direction dir)
{
  // si había un idleTimer corriendo, lo cancelamos
  _idleTimer->stop();

  // guardamos la dirección para el loop
  _currentDir = dir;

  // reiniciamos contadores y arrancamos el timer de frames
  _curFrame = 0;
  if (!_frames[dir].isEmpty())
    _frameTimer->start(duration / _frames[dir].size());

  // preparamos la animación de posición
  _moveAnim->stop();
  _moveAnim->setDuration(duration);
  _moveAnim->setStartValue(pos());
  _moveAnim->setEndValue(QPointF(x,y));
  _moveAnim->start();
}

// ————— SLOTS —————

void PlayerItem::onFrameTimeout()
{
  auto &v = _frames[_currentDir];
  if (v.isEmpty()) {
    _frameTimer->stop();
    return;
  }
  setPixmap(v[_curFrame++ % v.size()]);
}

void PlayerItem::onMoveFinished()
{
  // 1) paramos el loop de frames
  _frameTimer->stop();

  // 2) dejamos el último frame de la animación
  auto &v = _frames[_currentDir];
  if (!v.isEmpty())
    setPixmap(v.back());

  // 3) al cabo de unos segundos volvemos a idle
  _idleTimer->start(IDLE_RETURN_MS);
}

void PlayerItem::onIdleTimeout()
{
  // volvemos a mostrar el idle original
  setPixmap(_idlePixmap);
  _currentDir = Down;
}