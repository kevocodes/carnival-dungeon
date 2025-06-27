#include "PlayerItem.h"
#include "AssetManager.h"
#include "ScaleConfig.h"

PlayerItem::PlayerItem(QGraphicsItem* parent)
  : QObject(nullptr),
    QGraphicsPixmapItem(parent),
    _moveAnim(new QPropertyAnimation(this, "pos")),
    _frameTimer(new QTimer(this)),
    _curFrame(0)
{
    _frameTimer->setInterval(100);
    connect(_frameTimer, &QTimer::timeout, this, [&](){
        auto& v = _frames[_curFrame % 4];
        if (!v.isEmpty())
            setPixmap(v[_curFrame++ % v.size()]);
    });
}

void PlayerItem::loadSprites(const QString& baseName) {
    // — idle frame —
    auto &idleFrames = AssetManager::characterFrames(baseName + "_iddle");
    if (idleFrames.isEmpty()) return;
    setPixmap(idleFrames[0]);

    // — pivote en el centro del PNG original —
    const QPixmap &pm = pixmap();
    setOffset(-pm.width() * 0.5, -pm.height() * 0.5);

    // — aplica la escala uniforme —
    setScale(PLAYER_SCALE);

    // — carga los demás frames (igual que antes) —
    auto loadDir = [&](Direction d, const QString& dir){
        _frames[d] = AssetManager::characterFrames(baseName + "_walk_" + dir);
    };
    loadDir(Down,  "down");
    loadDir(Left,  "left");
    loadDir(Right, "right");
    loadDir(Up,    "up");
}

void PlayerItem::walkTo(qreal x, qreal y, int duration, Direction dir) {
    _moveAnim->stop();
    _moveAnim->setDuration(duration);
    _moveAnim->setStartValue(pos());
    _moveAnim->setEndValue(QPointF(x,y));
    _moveAnim->start();

    _curFrame = 0;
    _frameTimer->start(duration / (_frames[dir].size()>1 ? _frames[dir].size() : 1));

    connect(_moveAnim, &QPropertyAnimation::finished, this, [=](){
        _frameTimer->stop();
        setPixmap(_frames[dir][0]);
    });
}